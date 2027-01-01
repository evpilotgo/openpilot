"""Rivian navigation feed: protocol constants, a tiny protobuf decoder and the trip logic.

No openpilot imports and no third-party packages, so it can be tested anywhere and
needs nothing installed on the comma. Used by rivian_bridge.py (the onroad process),
rivian_auth.py (Developer menu sign-in), and rivian_setup.py (SSH fallback).

Schema: Rivian's unofficial "Parallax" navigation topics, as reverse-engineered by
rivian-python-client 2.9.1 (rivian/parallax/proto/navigation.proto). Field numbers:
  TripInfo { trip_id=1 string; trip=3 Trip }
  Trip { distance=1 double; waypoint=3 repeated WaypointWrapper }
  WaypointWrapper { place=1 Place; charging_stop=2 ChargingStop }
  Place { location=1 Geo; snapped_location=2 Geo; status=3 enum; name=4; place_id=5 }
  ChargingStop { station_id=1; label=2; location=3 Geo; is_system_added=12 bool; status=17 enum }
  TripProgress { next_stop_index=3 int32 }
  Geo { latitude=1 double; longitude=2 double }
  StopStatus { STOPPING=0 ARRIVED=1 NEXT_STOP=2 FUTURE=3 }
"""

from __future__ import annotations

import base64
import hashlib
import json
import math
import os
import struct
from collections.abc import Iterator
from dataclasses import dataclass
from datetime import datetime, UTC
from typing import Any

RIVIAN_DIR = os.environ.get("RIVIAN_DIR", "/data/rivian")
SESSION_FILE = os.path.join(RIVIAN_DIR, "session.json")
STATUS_FILE = os.path.join(RIVIAN_DIR, "status.json")

GRAPHQL_GATEWAY = "https://rivian.com/api/gql/gateway/graphql"
GRAPHQL_WEBSOCKET = "wss://api.rivian.com/gql-consumer-subscriptions/graphql"
APOLLO_CLIENT_NAME = "com.rivian.ios.consumer-apollo-ios"
USER_AGENT = "RivianApp/707 CFNetwork/1237 Darwin/20.4.0"
BASE_HEADERS = {
  "User-Agent": USER_AGENT,
  "Accept": "application/json",
  "Content-Type": "application/json",
  "Apollographql-Client-Name": APOLLO_CLIENT_NAME,
}

TRIP_INFO = "navigation.navigation_service.trip_info"
TRIP_PROGRESS = "navigation.navigation_service.trip_progress"
NAV_TOPICS = [TRIP_INFO, TRIP_PROGRESS]

SUBSCRIPTION_QUERY = ("subscription ParallaxMessages($vehicleId: String!, $rvms: [String!]) { " +
                      "parallaxMessages(vehicleId: $vehicleId, rvms: $rvms) { payload timestamp rvm } }")

CLEAR_DELAY = 5.0            # empty trip_info then stops within this = a change, not a cancel
MAX_TRIP_AGE = 12 * 3600.0   # a trip_info with stops older than this is ignored
FRESH_EMPTY = MAX_TRIP_AGE   # an empty trip_info replayed after a reconnect still ends the trip
FUTURE_SLACK = 60.0          # a frame stamped further ahead than this only advances ordering to now + this
MAX_PROGRESS_AGE = 600.0
SANE_EPOCH = 1_700_000_000   # before this the clock isn't set yet; skip age checks

_STATUS = {0: "stopping", 1: "arrived", 2: "next_stop", 3: "future"}


# ----------------------------------------------------------------------------- files

def read_json(path: str) -> dict[str, Any]:
  """{} when it isn't there or can't be read"""
  try:
    with open(path) as f:
      data = json.load(f)
  except (OSError, ValueError):
    return {}
  return data if isinstance(data, dict) else {}


def write_json(path: str, data: dict[str, Any], mode: int = 0o666, **kwargs: Any) -> None:
  """Swapped in whole, so a reader never sees half a file. [mode] is narrowed by the umask, [kwargs] go to json.dump"""
  tmp = path + ".tmp"
  with os.fdopen(os.open(tmp, os.O_WRONLY | os.O_CREAT | os.O_TRUNC, mode), "w") as f:
    json.dump(data, f, **kwargs)
  os.replace(tmp, path)


def token_id(token: str) -> str:
  """Tells two session tokens apart without storing one"""
  return hashlib.sha256(token.encode()).hexdigest()[:12]


# ----------------------------------------------------------------------------- protobuf

class DecodeError(Exception):
  pass


def _varint(buf: bytes, i: int) -> tuple[int, int]:
  shift = result = 0
  while True:
    if i >= len(buf):
      raise DecodeError("truncated varint")
    b = buf[i]
    i += 1
    result |= (b & 0x7F) << shift
    if not b & 0x80:
      return result, i
    shift += 7
    if shift > 63:
      raise DecodeError("varint too long")


def _fields(buf: bytes) -> Iterator[tuple[int, int, Any]]:
  """(field number, wire type, value). Unknown fields are returned too, so callers skip them."""
  i = 0
  while i < len(buf):
    key, i = _varint(buf, i)
    num, wt = key >> 3, key & 7
    if wt == 0:
      val, i = _varint(buf, i)
    elif wt == 1:
      if i + 8 > len(buf):
        raise DecodeError("truncated fixed64")
      val, i = buf[i:i + 8], i + 8
    elif wt == 2:
      n, i = _varint(buf, i)
      if i + n > len(buf):
        raise DecodeError("truncated bytes")
      val, i = buf[i:i + n], i + n
    elif wt == 5:
      if i + 4 > len(buf):
        raise DecodeError("truncated fixed32")
      val, i = buf[i:i + 4], i + 4
    else:
      raise DecodeError(f"unsupported wire type {wt}")
    yield num, wt, val


def _double(wt: int, val: Any) -> float | None:
  return struct.unpack("<d", val)[0] if wt == 1 else None


def _int32(val: int) -> int:
  val &= 0xFFFFFFFF
  return val - (1 << 32) if val >= 1 << 31 else val


def _text(wt: int, val: Any) -> str | None:
  return val.decode("utf-8", "replace") if wt == 2 else None


def _valid_coords(lat: float | None, lon: float | None) -> bool:
  return (lat is not None and lon is not None and
          math.isfinite(lat) and math.isfinite(lon) and
          -90 <= lat <= 90 and -180 <= lon <= 180 and
          not (lat == 0 and lon == 0))


def _geo(buf: bytes) -> tuple[float | None, float | None]:
  lat = lon = None
  for num, wt, val in _fields(buf):
    if num == 1:
      lat = _double(wt, val)
    elif num == 2:
      lon = _double(wt, val)
  return lat, lon


def _place(buf: bytes) -> dict[str, Any]:
  out: dict[str, Any] = {"type": "place", "status": _STATUS[0]}
  snapped: tuple[float | None, float | None] = (None, None)
  for num, wt, val in _fields(buf):
    if num == 1 and wt == 2:
      lat, lon = _geo(val)
      if lat is not None:
        out["latitude"] = lat
      if lon is not None:
        out["longitude"] = lon
    elif num == 2 and wt == 2:
      snapped = _geo(val)
    elif num == 3 and wt == 0:
      out["status"] = _STATUS.get(val, "unknown")
    elif num == 4:
      out["name"] = _text(wt, val)
    elif num == 5:
      out["placeId"] = _text(wt, val)
  # Like rivian-python-client: only keep a valid road-snapped point when it differs (or raw coords are absent)
  if _valid_coords(snapped[0], snapped[1]):
    slat, slon = float(snapped[0]), float(snapped[1])  # type: ignore[arg-type]
    if ("latitude" not in out or "longitude" not in out or
        abs(slat - out["latitude"]) > 1e-5 or abs(slon - out["longitude"]) > 1e-5):
      out["snappedLatitude"], out["snappedLongitude"] = slat, slon
  return out


def _charging_stop(buf: bytes) -> dict[str, Any]:
  out: dict[str, Any] = {"type": "chargingStop", "status": _STATUS[0], "isSystemAdded": False}
  for num, wt, val in _fields(buf):
    if num == 1:
      out["stationId"] = _text(wt, val)
    elif num == 2:
      out["label"] = _text(wt, val)
    elif num == 3 and wt == 2:
      lat, lon = _geo(val)
      if lat is not None:
        out["latitude"] = lat
      if lon is not None:
        out["longitude"] = lon
    elif num == 12 and wt == 0:
      out["isSystemAdded"] = bool(val)
    elif num == 17 and wt == 0:
      out["status"] = _STATUS.get(val, "unknown")
  return out


def decode_trip_info(raw: bytes) -> dict[str, Any]:
  out: dict[str, Any] = {"waypoints": []}
  for num, wt, val in _fields(raw):
    if num == 1:
      out["tripId"] = _text(wt, val)
    elif num == 3 and wt == 2:
      for tnum, twt, tval in _fields(val):
        if tnum == 1:
          out["distance"] = _double(twt, tval)
        elif tnum == 3 and twt == 2:
          for wnum, wwt, wval in _fields(tval):
            if wnum == 1 and wwt == 2:
              out["waypoints"].append(_place(wval))
            elif wnum == 2 and wwt == 2:
              out["waypoints"].append(_charging_stop(wval))
  return out


def decode_trip_progress(raw: bytes) -> dict[str, Any]:
  out: dict[str, Any] = {"nextStopIndex": 0}
  for num, wt, val in _fields(raw):
    if num == 3 and wt == 0:
      out["nextStopIndex"] = _int32(val)
    elif num == 4:
      out["distanceRemaining"] = _double(wt, val)
  return out


def _parse_ts(ts: Any) -> float | None:
  if ts is None or isinstance(ts, bool):
    return None
  try:
    val = float(ts) / 1000.0
    return val if math.isfinite(val) else None
  except (TypeError, ValueError):
    pass
  if isinstance(ts, str):
    try:
      dt = datetime.fromisoformat(ts.replace("Z", "+00:00"))
      if dt.tzinfo is None:
        dt = dt.replace(tzinfo=UTC)
      val = dt.timestamp()
      return val if math.isfinite(val) else None
    except ValueError:
      return None
  return None


def frame_payload(message: dict[str, Any]) -> bytes:
  try:
    return base64.b64decode(message.get("payload") or "")
  except Exception as err:
    raise DecodeError("bad base64") from err


def decode_frame(message: dict[str, Any]) -> tuple[str, dict[str, Any]] | None:
  """A parallaxMessages item {payload, timestamp, rvm} -> (rvm, decoded) with
  decoded["timestamp"] in epoch seconds. None for other topics. Raises DecodeError."""
  rvm = message.get("rvm")
  if rvm not in NAV_TOPICS:
    return None
  raw = frame_payload(message)
  decoded = decode_trip_info(raw) if rvm == TRIP_INFO else decode_trip_progress(raw)
  decoded["timestamp"] = _parse_ts(message.get("timestamp"))
  return rvm, decoded


# ----------------------------------------------------------------------------- trip logic

@dataclass(frozen=True)
class Target:
  kind: str          # "place" or "chargingStop"
  latitude: float
  longitude: float
  label: str         # never logged (location data); shown only in the SSH tool
  index: int
  count: int
  trip_id: str | None = None

  @property
  def key(self) -> tuple:
    base = (self.kind, round(self.latitude, 5), round(self.longitude, 5))
    return (*base, self.trip_id) if self.trip_id else base

  def describe(self) -> str:
    """Log-safe: no name, no coordinates."""
    what = "charging stop" if self.kind == "chargingStop" else "stop"
    return f"{what} {self.index + 1} of {self.count}"


def stop_coords(stop: dict[str, Any]) -> tuple[float, float] | None:
  if stop.get("type") == "place":
    lat = stop.get("snappedLatitude", stop.get("latitude"))
    lon = stop.get("snappedLongitude", stop.get("longitude"))
  else:
    lat, lon = stop.get("latitude"), stop.get("longitude")
  if not _valid_coords(lat, lon):
    return None
  return float(lat), float(lon)  # type: ignore[arg-type]


class TripTracker:
  """Rivian trip -> the one stop the comma should route to next (or None).

  openpilot's navd routes to a single point, so the comma gets the stop the car is
  driving to next (a place or a charging stop, including chargers Rivian adds), not
  the final destination, and moves on when Rivian's next_stop_index moves.
  """

  def __init__(self) -> None:
    self.stops: list[dict[str, Any]] = []
    self.next_index: int | None = None
    self.clear_at: float | None = None
    self.trip_id: str | None = None
    self.last_ts: dict[str, float] = {}
    self._pending_progress: tuple[int, float | None] | None = None

  @staticmethod
  def _age(ts: float | None, now: float) -> float:
    if ts is None or now < SANE_EPOCH:
      return 0.0
    return now - ts

  def _out_of_order(self, topic: str, ts: float | None) -> bool:
    """Read-only: a frame older than the last one used on this topic."""
    if ts is None:
      return False
    last = self.last_ts.get(topic)
    return last is not None and ts < last

  def _record(self, topic: str, ts: float | None, now: float) -> None:
    """Called only for frames that were used, so a skipped frame never blocks later ones."""
    if ts is None:
      return
    clamped = min(ts, now + FUTURE_SLACK) if now >= SANE_EPOCH else ts
    prev = self.last_ts.get(topic)
    self.last_ts[topic] = max(prev, clamped) if prev is not None else clamped

  def on_trip_info(self, decoded: dict[str, Any], now: float) -> str | None:
    """Returns a log-safe note when a frame is skipped."""
    ts = decoded.get("timestamp")
    if self._out_of_order(TRIP_INFO, ts):
      return "skipped an out-of-order trip_info"
    raw_waypoints = decoded.get("waypoints") or []
    stops = [w for w in raw_waypoints
             if w.get("type") in ("place", "chargingStop") and stop_coords(w)]
    if stops:
      if self._age(ts, now) > MAX_TRIP_AGE:
        return "skipped a trip_info older than 12 hours"
      trip_id = decoded.get("tripId")
      was_empty = not self.stops
      if len(stops) != len(self.stops) or trip_id != self.trip_id:
        self.next_index = None   # a different trip or stop list: progress starts over
      self.stops = stops
      self.trip_id = trip_id
      self.clear_at = None
      if was_empty and self._pending_progress is not None:
        p_idx, p_ts = self._pending_progress
        if (0 <= p_idx < len(stops) and
            self._age(p_ts, now) <= MAX_PROGRESS_AGE and
            (ts is None or p_ts is None or p_ts >= ts)):
          self.next_index = p_idx
      self._pending_progress = None
    elif raw_waypoints:
      return "skipped a trip_info without valid coordinates"
    elif self.stops:
      if self._age(ts, now) > FRESH_EMPTY:
        return "skipped an old empty trip_info"
      if self.clear_at is None:
        self.clear_at = now + CLEAR_DELAY
    elif self._age(ts, now) > FRESH_EMPTY:
      return None
    self._record(TRIP_INFO, ts, now)
    return None

  def on_progress(self, decoded: dict[str, Any], now: float) -> None:
    ts = decoded.get("timestamp")
    if self._out_of_order(TRIP_PROGRESS, ts) or self._age(ts, now) > MAX_PROGRESS_AGE:
      return
    index = decoded.get("nextStopIndex")
    if not isinstance(index, int) or isinstance(index, bool) or index < 0:
      return
    if not self.stops:
      self._pending_progress = (index, ts)
      self._record(TRIP_PROGRESS, ts, now)
      return
    if index < len(self.stops):
      self.next_index = index
      self._record(TRIP_PROGRESS, ts, now)

  def tick(self, now: float) -> None:
    if self.clear_at is not None and now >= self.clear_at:
      self.stops, self.next_index, self.clear_at, self.trip_id = [], None, None, None
      self._pending_progress = None

  def target(self) -> Target | None:
    if not self.stops:
      return None
    n = len(self.stops)
    index = self.next_index if self.next_index is not None and 0 <= self.next_index < n else None
    if index is None:
      index = next((i for i, s in enumerate(self.stops) if s.get("status") == "next_stop"), None)
    if index is None:
      index = next((i for i, s in enumerate(self.stops) if s.get("status") != "arrived"), n - 1)
    stop = self.stops[index]
    lat, lon = stop_coords(stop)  # type: ignore[misc]
    if stop.get("type") == "chargingStop":
      label = f"Charging: {stop.get('label') or stop.get('stationId') or 'charger'}"
    else:
      label = stop.get("name") or ""
    return Target(stop["type"], lat, lon, label, index, n, self.trip_id)


class DestinationWriter:
  """Applies targets to openpilot's NavDestination param (what athena's setNavDestination
  and webrtcd's navDestination also write). `params` needs get/put/remove.

  - Writes only when the Rivian target changes, so navd's own clear on arrival and a
    destination set by hand (RiView Navigate, comma connect) are left alone until the
    Rivian's next stop changes.
  - Clears only a destination this process wrote and that is still there.
  """

  def __init__(self, params: Any) -> None:
    self.params = params
    self.key: tuple | None = None
    self.written: dict[str, float] | None = None

  def apply(self, target: Target | None) -> str | None:
    """Returns a log-safe description of what changed, or None."""
    if target is None:
      if self.key is None:
        return None
      self.key = None
      if self.written is not None and self.params.get("NavDestination") == self.written:
        self.params.remove("NavDestination")
        self.written = None
        return "cleared the destination (Rivian trip ended)"
      self.written = None
      return "Rivian trip ended; destination wasn't ours anymore, left it"
    if target.key == self.key:
      return None
    dest = {"latitude": target.latitude, "longitude": target.longitude}
    self.params.put("NavDestination", dest, block=True)
    self.key, self.written = target.key, dest
    return f"set the destination to {target.describe()}"
