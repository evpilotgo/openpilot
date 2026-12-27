"""Rivian vehicle data for RiView: decoders for Rivian's vehicle topics, the trip as the app shows it, and each
drive's efficiency.

No openpilot imports and no third-party packages, like rivian_feed.py. rivian_bridge.py subscribes to
VEHICLE_TOPICS next to the navigation ones, keeps a VehicleState and writes it to LIVE_FILE (in RAM) for webrtcd,
which sends it to RiView once a second as "rivianState".

Schemas: Rivian's unofficial "Parallax" topics as reverse-engineered by rivian-python-client 2.9.2
(rivian/parallax/proto/{energy,dynamics,comfort,body,ota,energy_edge_compute,navigation}.proto).

The live file holds the trip's place names and coordinates (for the app's map): it lives in /dev/shm, is never logged
and is gone at power off.
"""

from __future__ import annotations

import base64
import json
import math
import os
import struct
from typing import Any

from openpilot.selfdrive.navigation.rivian_feed import (
  DecodeError, RIVIAN_DIR, TRIP_INFO, TRIP_PROGRESS, _double, _fields, _geo, _int32, _text, _valid_coords,
)

LIVE_FILE = os.environ.get("RIVIAN_LIVE_FILE", "/dev/shm/rivian_live.json")
DRIVES_FILE = os.path.join(RIVIAN_DIR, "drives.json")

BATTERY = "energy.high_voltage.battery_state"
LOW_VOLTAGE = "energy.low_voltage.battery_state"
RANGE = "dynamics.vehicle.range"
EFFICIENCY = "dynamics.vehicle.efficiency"
MASS = "dynamics.vehicle.mass_estimate"
DRIVE_MODE = "dynamics.vehicle.drive_mode"
TIRES = "dynamics.tires.state"
CABIN = "comfort.cabin.cabin_temperatures"
ODOMETER = "dynamics.vehicle.odometer"
BRAKE_FLUID = "dynamics.brakes.fluid_level"
TRAILER = "body.trailer.state"
OTA = "ota.deployment.state"
COLD_WEATHER = "energy_edge_compute.graphs.cold_weather_soc"
VEHICLE_TOPICS = [BATTERY, LOW_VOLTAGE, RANGE, EFFICIENCY, MASS, DRIVE_MODE, TIRES, CABIN, ODOMETER, BRAKE_FLUID, TRAILER,
                  OTA, COLD_WEATHER]

LIVE_WRITE_S = 1.0          # the live file is rewritten at most this often
MAX_POLYLINE_POINTS = 400   # the trip's outline is thinned to this many points for the app
MAX_DRIVES = 10
MIN_DRIVE_KM = 3.2          # shorter drives are too rough (pack energy comes 1-4 times a minute): not kept
MIN_DRIVE_KWH = 0.1
MIN_KM_PER_KWH = 0.8         # 0.5 mi/kWh: towing uphill in the cold
MAX_KM_PER_KWH = 9.7         # 6 mi/kWh: more than a Rivian manages, even downhill
DRIVE_SAVE_S = 60.0

_DRIVE_MODES = {2: "allPurpose", 3: "snow", 4: "allTerrain", 5: "drift", 6: "launch", 7: "fault", 8: "sport", 9: "conserve",
                10: "towing", 11: "allTerrain", 12: "softSand", 13: "rockCrawl", 14: "allTerrain", 15: "winter"}
_RANGE_THRESHOLD = {1: "normal", 2: "low", 3: "red", 4: "critical"}
_TEMP_IMPACT = {1: "none", 2: "may", 3: "yes"}
_TIRE_POS = {1: "fl", 2: "fr", 3: "rl", 4: "rr"}
_TIRE_STATUS = {1: "normal", 2: "high", 3: "low", 4: "puncture"}
_TRAILER = {1: "none", 2: "present", 3: "brakes", 4: "invalid"}
_INCIDENTS = {2: "closure", 3: "crash", 4: "construction", 5: "jam", 6: "police", 7: "speedCamera"}
_STOP_STATUS = {0: "stopping", 1: "arrived", 2: "next", 3: "future"}


def _float32(wt: int, val: Any) -> float | None:
  return struct.unpack("<f", val)[0] if wt == 5 else None


def _num(wt: int, val: Any) -> float | None:
  """a double or float field, whichever it was sent as"""
  if wt == 1:
    return _double(wt, val)
  if wt == 5:
    return _float32(wt, val)
  return None


def _finite(v: float | None, places: int = 2) -> float | None:
  return round(v, places) if v is not None and math.isfinite(v) else None


def _timestamp(buf: bytes) -> float | None:
  secs = nanos = 0
  for num, wt, val in _fields(buf):
    if num == 1 and wt == 0:
      secs = val
    elif num == 2 and wt == 0:
      nanos = val
  return secs + nanos / 1e9 if secs else None


# ----------------------------------------------------------------------------- vehicle topics

def decode_battery(raw: bytes) -> dict[str, Any]:
  out: dict[str, Any] = {}
  for num, wt, val in _fields(raw):
    if num == 1 and wt == 2:
      soc = cap = None
      for n, w, v in _fields(val):
        if n == 1:
          soc = _num(w, v)
        elif n == 2:
          cap = _num(w, v)
      out["soc"] = _finite(soc, 1)
      # pack_energy is the pack's usable size, not what's left in it: 119.8 kWh at 69 % on Gerry's truck (2026-12-26),
      # and it hardly moves while driving. What's left is the charge times that
      out["capacityKwh"] = _finite(cap, 1)
      if soc is not None and cap is not None and math.isfinite(soc) and math.isfinite(cap):
        out["packKwh"] = _finite(soc / 100.0 * cap, 2)
    elif num == 2 and wt == 2:
      for n, w, v in _fields(val):
        key = {1: "cellAvgC", 2: "cellMaxC", 3: "cellMinC"}.get(n)
        if key:
          out[key] = _finite(_num(w, v), 1)
    elif num == 4 and wt == 0:
      out["coldPower"] = val == 2
  return {k: v for k, v in out.items() if v is not None}


def decode_low_voltage(raw: bytes) -> dict[str, Any]:
  for num, wt, val in _fields(raw):
    if num == 1 and wt == 0:
      return {"lowVoltage": {1: "normal", 2: "low"}.get(val, "unknown")}
  return {}


def decode_range(raw: bytes) -> dict[str, Any]:
  out: dict[str, Any] = {}
  for num, wt, val in _fields(raw):
    if num == 1 and wt == 0:
      out["rangeKm"] = _int32(val)
    elif num == 2 and wt == 0:
      out["rangeThreshold"] = _RANGE_THRESHOLD.get(val, "normal")
    elif num == 3 and wt == 0:
      out["rangeColdImpact"] = _TEMP_IMPACT.get(val, "none")
  return out


def decode_efficiency(raw: bytes) -> dict[str, Any]:
  out: dict[str, Any] = {}
  history: list[tuple[int, int]] = []
  for num, wt, val in _fields(raw):
    if num == 1 and wt == 0:
      out["whPerKm"] = _int32(val)
    elif num == 3 and wt == 2:
      idx = value = 0
      for n, w, v in _fields(val):
        if n == 1 and w == 0:
          idx = _int32(v)
        elif n == 2 and w == 0:
          value = _int32(v)
      history.append((idx, value))
  if history:
    out["rivianHistoryWhPerKm"] = [v for _, v in sorted(history)]
  return out


def decode_mass(raw: bytes) -> dict[str, Any]:
  for num, wt, val in _fields(raw):
    if num == 1 and wt == 0:
      return {"massKg": _int32(val)}
  return {}


def decode_drive_mode(raw: bytes) -> dict[str, Any]:
  out: dict[str, Any] = {"limitedAccelCold": False, "limitedRegenCold": False}
  for num, wt, val in _fields(raw):
    if num == 1 and wt == 0 and val in _DRIVE_MODES:
      out["driveMode"] = _DRIVE_MODES[val]
    elif num == 8 and wt == 0:
      out["limitedAccelCold"] = bool(val)
    elif num == 9 and wt == 0:
      out["limitedRegenCold"] = bool(val)
  return out


def decode_tires(raw: bytes) -> dict[str, Any]:
  tires: dict[str, dict[str, Any]] = {}
  for num, wt, val in _fields(raw):
    if num == 2 and wt == 2:
      pos, tire = None, {}
      for n, w, v in _fields(val):
        if n == 1 and w == 0:
          pos = _TIRE_POS.get(v)
        elif n == 2 and w == 0:
          tire["status"] = _TIRE_STATUS.get(v, "normal")
        elif n == 3:
          tire["bar"] = _finite(_num(w, v), 2)
        elif n == 4 and w == 0:
          tire["valid"] = v == 0
      if pos and tire.get("bar") is not None:
        tires[pos] = tire
  return {"tires": tires} if tires else {}


def decode_cabin(raw: bytes) -> dict[str, Any]:
  out: dict[str, Any] = {}
  for num, wt, val in _fields(raw):
    key = {2: "outsideC", 3: "insideC", 4: "setC"}.get(num)
    if key:
      out[key] = _finite(_num(wt, val), 1)
  return {k: v for k, v in out.items() if v is not None}


def decode_odometer(raw: bytes) -> dict[str, Any]:
  for num, wt, val in _fields(raw):
    if num == 1 and wt == 0:
      return {"odometerKm": val}
  return {}


def decode_brake_fluid(raw: bytes) -> dict[str, Any]:
  for num, wt, val in _fields(raw):
    if num == 1 and wt == 0:
      return {"brakeFluidLow": val == 2}
  return {}


def decode_trailer(raw: bytes) -> dict[str, Any]:
  for num, wt, val in _fields(raw):
    if num == 1 and wt == 0:
      return {"trailer": _TRAILER.get(val, "none")}
  return {"trailer": "none"}


def _version(buf: bytes) -> str | None:
  for num, wt, val in _fields(buf):
    if num == 1:
      return _text(wt, val)
  return None


def decode_ota(raw: bytes) -> dict[str, Any]:
  """the firmware's installed version, and the one waiting to install when there is one"""
  for num, wt, val in _fields(raw):
    if num != 1 or wt != 2:
      continue
    category, installed, available = None, None, None
    for n, w, v in _fields(val):
      if n == 1 and w == 0:
        category = v
      elif n == 2 and w == 2:
        installed = _version(v)
      elif n == 4 and w == 2:
        for pn, pw, pv in _fields(v):
          if pn == 2 and pw == 2:
            available = _version(pv)
    if category == 1:  # firmware
      return {"softwareInstalled": installed, "softwareAvailable": available if available and available != installed else None}
  return {}


def decode_cold_weather(raw: bytes) -> dict[str, Any]:
  for num, wt, val in _fields(raw):
    if num == 3 and wt == 0:
      return {"coldRangeKm": _int32(val)}
  return {}


_DECODERS = {
  BATTERY: decode_battery, LOW_VOLTAGE: decode_low_voltage, RANGE: decode_range, EFFICIENCY: decode_efficiency, MASS: decode_mass,
  DRIVE_MODE: decode_drive_mode, TIRES: decode_tires, CABIN: decode_cabin, ODOMETER: decode_odometer,
  BRAKE_FLUID: decode_brake_fluid, TRAILER: decode_trailer, OTA: decode_ota, COLD_WEATHER: decode_cold_weather,
}


def decode_vehicle_frame(message: dict[str, Any]) -> tuple[str, dict[str, Any]] | None:
  """a parallaxMessages item of a vehicle topic -> (rvm, fields). None for other topics. Raises DecodeError."""
  rvm = message.get("rvm")
  decoder = _DECODERS.get(rvm)  # type: ignore[arg-type]
  if decoder is None:
    return None
  try:
    raw = base64.b64decode(message.get("payload") or "")
  except Exception as err:
    raise DecodeError("bad base64") from err
  return rvm, decoder(raw)  # type: ignore[return-value]


# ----------------------------------------------------------------------------- the trip, for the app

def decode_polyline(encoded: str) -> list[tuple[float, float]]:
  """Google's encoded polyline -> [(lat, lon)]"""
  points, idx, lat, lon = [], 0, 0, 0
  while idx < len(encoded):
    for coord in (0, 1):
      shift = result = 0
      while True:
        if idx >= len(encoded):
          return points
        b = ord(encoded[idx]) - 63
        idx += 1
        result |= (b & 0x1F) << shift
        shift += 5
        if b < 0x20:
          break
      delta = ~(result >> 1) if result & 1 else result >> 1
      if coord == 0:
        lat += delta
      else:
        lon += delta
    points.append((lat / 1e5, lon / 1e5))
  return points


def thin(points: list[tuple[float, float]], limit: int = MAX_POLYLINE_POINTS) -> list[tuple[float, float]]:
  if len(points) <= limit:
    return points
  step = (len(points) - 1) / (limit - 1)
  return [points[round(i * step)] for i in range(limit)]


def _metres(a: tuple[float, float], b: tuple[float, float]) -> float:
  dlat = (b[0] - a[0]) * 111320.0
  dlon = (b[1] - a[1]) * 111320.0 * math.cos(math.radians((a[0] + b[0]) / 2))
  return math.hypot(dlat, dlon)


def _trip_place(buf: bytes) -> dict[str, Any]:
  out: dict[str, Any] = {"kind": "place"}
  snapped: tuple[float | None, float | None] = (None, None)
  for num, wt, val in _fields(buf):
    if num == 1 and wt == 2:
      out["lat"], out["lon"] = _geo(val)
    elif num == 2 and wt == 2:
      snapped = _geo(val)
    elif num == 3 and wt == 0:
      out["status"] = _STOP_STATUS.get(val, "future")
    elif num == 4:
      out["name"] = _text(wt, val)
    elif num == 7:
      out["soc"] = _finite(_double(wt, val), 1)
    elif num == 8:
      out["rangeKm"] = _finite((_double(wt, val) or 0.0) / 1000.0, 1)
    elif num == 9 and wt == 2:
      out["arrival"] = _timestamp(val)
  if _valid_coords(*snapped):
    out["lat"], out["lon"] = snapped
  return out


def _trip_charger(buf: bytes) -> dict[str, Any]:
  out: dict[str, Any] = {"kind": "charger"}
  for num, wt, val in _fields(buf):
    if num == 2:
      out["name"] = _text(wt, val)
    elif num == 3 and wt == 2:
      out["lat"], out["lon"] = _geo(val)
    elif num == 4:
      out["chargeMin"] = _finite((_double(wt, val) or 0.0) / 60.0, 0)
    elif num == 6:
      out["arriveSoc"] = _finite(_double(wt, val), 1)
    elif num == 8:
      out["leaveSoc"] = _finite(_double(wt, val), 1)
    elif num == 10 and wt == 2:
      out["departure"] = _timestamp(val)
    elif num == 11 and wt == 2:
      out["arrival"] = _timestamp(val)
    elif num == 17 and wt == 0:
      out["status"] = _STOP_STATUS.get(val, "future")
  return out


def _leg(buf: bytes) -> dict[str, Any]:
  out: dict[str, Any] = {"incidents": []}
  for num, wt, val in _fields(buf):
    if num == 4:
      out["polyline"] = _text(wt, val) or ""
    elif num == 9 and wt == 2:
      first, kind = 0, None
      for n, w, v in _fields(val):
        if n == 1 and w == 0:
          first = _int32(v)
        elif n == 3 and w == 0:
          kind = _INCIDENTS.get(v)
      if kind:
        out["incidents"].append((first, kind))
  return out


def decode_trip_detail(raw: bytes) -> dict[str, Any]:
  """trip_info -> the trip as the app shows it: stops with arrival battery and times, the outline, what's ahead"""
  out: dict[str, Any] = {"stops": [], "legs": []}
  for num, wt, val in _fields(raw):
    if num == 1:
      out["tripId"] = _text(wt, val)
    elif num == 3 and wt == 2:
      for tn, tw, tv in _fields(val):
        if tn == 1:
          out["distanceKm"] = _finite((_double(tw, tv) or 0.0) / 1000.0, 1)
        elif tn == 2:
          out["durationS"] = _finite(_double(tw, tv), 0)
        elif tn == 3 and tw == 2:
          for wn, ww, wv in _fields(tv):
            if wn == 1 and ww == 2:
              out["stops"].append(_trip_place(wv))
            elif wn == 2 and ww == 2:
              out["stops"].append(_trip_charger(wv))
        elif tn == 4 and tw == 2:
          out["legs"].append(_leg(tv))
        elif tn == 6:
          out["finalSoc"] = _finite(_double(tw, tv), 1)
        elif tn == 10:
          out["polyline"] = _text(tw, tv) or ""
    elif num == 7 and wt == 2:
      for fn, fw, fv in _fields(val):
        if fn == 2:
          out["fasterSavesS"] = _finite(_double(fw, fv), 0)
  out["stops"] = [s for s in out["stops"] if _valid_coords(s.get("lat"), s.get("lon"))]
  return out


def decode_trip_progress_detail(raw: bytes) -> dict[str, Any]:
  out: dict[str, Any] = {"nextStopIndex": 0}
  for num, wt, val in _fields(raw):
    if num == 1 and wt == 2:
      out["nextEta"] = _timestamp(val)
    elif num == 2 and wt == 2:
      out["finalEta"] = _timestamp(val)
    elif num == 3 and wt == 0:
      out["nextStopIndex"] = _int32(val)
    elif num == 4:
      out["legRemainingKm"] = _finite((_double(wt, val) or 0.0) / 1000.0, 1)
    elif num == 5:
      out["legRemainingS"] = _finite(_double(wt, val), 0)
    elif num == 6 and wt == 2:
      for fn, fw, fv in _fields(val):
        if fn == 1 and fw == 2:
          out["lat"], out["lon"] = _geo(fv)
  return out


def incidents_ahead(leg: dict[str, Any], here: tuple[float, float] | None) -> list[dict[str, Any]]:
  """the incidents on a leg still ahead of [here], nearest first, each with its distance along the road (km)"""
  points = decode_polyline(leg.get("polyline") or "")
  if not points or not leg.get("incidents"):
    return []
  start = 0
  if here is not None:
    start = min(range(len(points)), key=lambda i: _metres(here, points[i]))
  along = [0.0] * len(points)
  for i in range(1, len(points)):
    along[i] = along[i - 1] + _metres(points[i - 1], points[i])
  ahead = []
  for first, kind in leg["incidents"]:
    if 0 <= first < len(points) and first >= start:
      ahead.append({"kind": kind, "km": round((along[first] - along[start]) / 1000.0, 1)})
  return sorted(ahead, key=lambda a: a["km"])


class TripView:
  """the latest trip_info and trip_progress, combined for the app"""

  def __init__(self) -> None:
    self.detail: dict[str, Any] | None = None
    self.progress: dict[str, Any] = {}

  def on_frame(self, rvm: str, payload: str) -> None:
    raw = base64.b64decode(payload or "")
    if rvm == TRIP_INFO:
      detail = decode_trip_detail(raw)
      self.detail = detail if detail["stops"] else None
    elif rvm == TRIP_PROGRESS:
      self.progress = decode_trip_progress_detail(raw)

  def to_app(self) -> dict[str, Any] | None:
    d = self.detail
    if d is None:
      return None
    nxt = max(0, min(self.progress.get("nextStopIndex", 0), len(d["stops"]) - 1))
    here = (self.progress["lat"], self.progress["lon"]) if _valid_coords(self.progress.get("lat"), self.progress.get("lon")) else None
    legs = d.get("legs") or []
    ahead = incidents_ahead(legs[nxt], here) if nxt < len(legs) else []
    return {
      "tripId": d.get("tripId"),
      "stops": d["stops"],
      "nextStopIndex": nxt,
      "nextEta": self.progress.get("nextEta"),
      "finalEta": self.progress.get("finalEta"),
      "legRemainingKm": self.progress.get("legRemainingKm"),
      "legRemainingS": self.progress.get("legRemainingS"),
      "finalSoc": d.get("finalSoc"),
      "fasterSavesS": d.get("fasterSavesS"),
      "incidentsAhead": ahead[:3],
      "outline": [[round(lat, 5), round(lon, 5)] for lat, lon in thin(decode_polyline(d.get("polyline") or ""))],
    }


# ----------------------------------------------------------------------------- each drive's efficiency

class DriveLog:
  """mi/kWh per drive, from the energy that left the pack and the distance driven. One drive is one run of the bridge
  (onroad). The last MAX_DRIVES are kept in DRIVES_FILE; the drive in progress is saved every minute and finished at the
  next start.

  Distance: the comma's own speed, integrated; Rivian's odometer (whole km) when that comes out well short.
  Energy: the charge used (%) times the pack's usable size (Rivian's pack_energy); without that, the size from Rivian's
  range and efficiency, and failing both the drop in the energy left."""

  def __init__(self, path: str = DRIVES_FILE) -> None:
    self.path = path
    self.km = 0.0                       # from the comma's speed
    self.odo_start: int | None = None   # Rivian's odometer, km
    self.odo_now: int | None = None
    self.start_kwh: float | None = None
    self.used_kwh = 0.0                 # from the pack energy
    self.pack_seen = False
    self.start_soc: float | None = None
    self.used_soc = 0.0                 # percent
    self.pack_size_kwh: float | None = None
    self.saved_at: float | None = None
    self.done: list[dict[str, float]] = []
    try:
      with open(path) as f:
        data = json.load(f)
      self.done = [d for d in data.get("done", []) if isinstance(d, dict) and self._believable(d)][-MAX_DRIVES:]
      self._finish(data.get("current"))
    except (OSError, ValueError, AttributeError):
      pass

  @staticmethod
  def _believable(drive: Any) -> bool:
    """long enough to mean something, and an efficiency a Rivian can do (drives measured from the pack's size before
    2026-12-26 came out at 20 to 200 mi/kWh)"""
    try:
      km, kwh = float(drive["km"]), float(drive["kwh"])
    except (KeyError, TypeError, ValueError):
      return False
    return km >= MIN_DRIVE_KM and kwh >= MIN_DRIVE_KWH and MIN_KM_PER_KWH <= km / kwh <= MAX_KM_PER_KWH

  def _finish(self, drive: Any) -> None:
    if isinstance(drive, dict) and self._believable(drive):
      self.done = (self.done + [{"km": round(drive["km"], 2), "kwh": round(drive["kwh"], 2)}])[-MAX_DRIVES:]

  def add_distance(self, metres: float) -> None:
    if metres > 0 and math.isfinite(metres):
      self.km += metres / 1000.0

  def on_odometer(self, km: Any) -> None:
    if isinstance(km, int) and km > 0:
      if self.odo_start is None or km < self.odo_start:
        self.odo_start = km
      self.odo_now = km

  def on_pack_energy(self, kwh: float | None) -> None:
    if kwh is None or not math.isfinite(kwh) or kwh <= 0:
      return
    self.pack_seen = True
    if self.start_kwh is None or kwh > self.start_kwh:  # first reading, or the pack gained (regen, a charge): start from here
      self.start_kwh = kwh + self.used_kwh if self.start_kwh is not None else kwh
    self.used_kwh = max(self.start_kwh - kwh, 0.0)

  def on_soc(self, soc: float | None, capacity_kwh: Any = None, range_km: Any = None, wh_per_km: Any = None) -> None:
    if soc is None or not math.isfinite(soc) or not 0 < soc <= 100:
      return
    if isinstance(capacity_kwh, (int, float)) and 50.0 <= capacity_kwh <= 200.0:   # a Rivian's pack: about 90 to 150 kWh
      self.pack_size_kwh = float(capacity_kwh)
    elif self.pack_size_kwh is None and isinstance(range_km, (int, float)) and isinstance(wh_per_km, (int, float)) and \
         range_km > 0 and wh_per_km > 0:
      # no pack size from Rivian: what Rivian's range takes to be left, over the charge
      size = range_km * wh_per_km / 1000.0 / (soc / 100.0)
      if 50.0 <= size <= 200.0:
        self.pack_size_kwh = size
    if self.start_soc is None or soc > self.start_soc:  # first reading, or the charge rose (regen, a charge)
      self.start_soc = soc + self.used_soc if self.start_soc is not None else soc
    self.used_soc = max(self.start_soc - soc, 0.0)

  @property
  def drive_km(self) -> float:
    odo = self.odo_now - self.odo_start if self.odo_now is not None and self.odo_start is not None else 0
    # the comma's speed is the finer measure; the odometer covers it when the speed didn't come through
    return float(odo) if odo >= 2 and self.km < 0.5 * odo else self.km

  @property
  def drive_kwh(self) -> float:
    """the charge used times the pack's size; the drop in the energy left when there's no size"""
    if self.pack_size_kwh is not None:
      return self.used_soc / 100.0 * self.pack_size_kwh
    return self.used_kwh if self.pack_seen else 0.0

  def save(self, now: float, force: bool = False) -> None:
    if not force and self.saved_at is not None and now - self.saved_at < DRIVE_SAVE_S:
      return
    self.saved_at = now
    try:
      tmp = self.path + ".tmp"
      with open(tmp, "w") as f:
        json.dump({"done": self.done, "current": {"km": round(self.drive_km, 3), "kwh": round(self.drive_kwh, 3)}}, f)
      os.replace(tmp, self.path)
    except OSError:
      pass

  def sources(self) -> dict[str, bool]:
    """which measures this drive is using, for the log (no values)"""
    return {"speed": self.km > 0, "odometer": self.drive_km != self.km, "pack": self.pack_size_kwh is None and self.pack_seen,
            "soc": self.pack_size_kwh is not None}

  def to_app(self) -> dict[str, Any]:
    return {"driveKm": round(self.drive_km, 2), "driveKwh": round(self.drive_kwh, 2), "drives": self.done}


# ----------------------------------------------------------------------------- the state RiView gets

class VehicleState:
  def __init__(self, drives: DriveLog | None = None) -> None:
    self.fields: dict[str, Any] = {}
    self.trip = TripView()
    self.drives = drives
    self.last_frame_at: float | None = None
    self._written_at: float | None = None
    self._dirty = False

  def on_vehicle(self, fields: dict[str, Any], wall: float) -> None:
    self.fields.update(fields)
    if self.drives is not None:
      if "packKwh" in fields:
        self.drives.on_pack_energy(fields["packKwh"])
      if "soc" in fields:
        self.drives.on_soc(fields["soc"], self.fields.get("capacityKwh"), self.fields.get("rangeKm"), self.fields.get("whPerKm"))
      if "odometerKm" in fields:
        self.drives.on_odometer(fields["odometerKm"])
    self.last_frame_at = wall
    self._dirty = True

  def on_trip(self, rvm: str, payload: str, wall: float) -> None:
    self.trip.on_frame(rvm, payload)
    self.last_frame_at = wall
    self._dirty = True

  def to_app(self) -> dict[str, Any]:
    return {"v": 1, "at": self.last_frame_at, **self.fields, **(self.drives.to_app() if self.drives else {}), "trip": self.trip.to_app()}

  def write(self, now: float, path: str = LIVE_FILE, force: bool = False) -> bool:
    """the state to the live file, at most once a LIVE_WRITE_S (the drive's distance changes it every second)"""
    if not force and self._written_at is not None and now - self._written_at < LIVE_WRITE_S:
      return False
    self._written_at = now
    self._dirty = False
    try:
      tmp = path + ".tmp"
      with open(tmp, "w") as f:
        json.dump(self.to_app(), f, separators=(",", ":"))
      os.replace(tmp, path)
      return True
    except OSError:
      return False


def read_live(path: str = LIVE_FILE) -> dict[str, Any] | None:
  try:
    with open(path) as f:
      data = json.load(f)
    return data if isinstance(data, dict) else None
  except (OSError, ValueError):
    return None

