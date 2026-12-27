#!/usr/bin/env python3
"""rivian_bridge: set the comma's nav destination from the Rivian's own navigation.

Runs onroad (see process_config: navigation on + /data/rivian/session.json present).
Listens to the Rivian's navigation feed in Rivian's cloud over one websocket, works out
the stop the car is driving to next (place or charging stop), and writes it to the
NavDestination param that navd routes to. Clears it when the Rivian's trip is cancelled,
but only if the destination is still the one this process set.

Needs internet on the comma while driving (navd needs it too) and a Rivian session
(Settings > Developer > Rivian Navigation Sync, or rivian_setup.py over SSH). Uses only
what openpilot already ships (websocket_client); nothing to install.

Never logs coordinates, place names or the session token.
"""

from __future__ import annotations

import hashlib
import json
import os
import random
import socket
import time
import uuid
from collections.abc import Callable
from typing import Any

import websocket  # websocket_client, already used by athenad

from openpilot.selfdrive.navigation.rivian_feed import (
  APOLLO_CLIENT_NAME, GRAPHQL_WEBSOCKET, NAV_TOPICS, RIVIAN_DIR, SESSION_FILE, STATUS_FILE,
  SUBSCRIPTION_QUERY, TRIP_INFO, USER_AGENT, DecodeError, DestinationWriter, TripTracker, decode_frame,
)
from openpilot.selfdrive.navigation.rivian_vehicle import VEHICLE_TOPICS, DriveLog, VehicleState, decode_vehicle_frame

ACK_TIMEOUT = 15.0
QUIET_RESUBSCRIBE = 60.0     # rivian-python-client resubscribes after a quiet minute; so do we
CONNECTS_PER_HOUR = 20
STEADY_S = 60.0              # a subscription that lasted this long resets the reconnect backoff
UNAUTHENTICATED = "Unauthenticated"
RATE_LIMITED = "Rate limited"
FORBIDDEN = 4403
DEAD_LINK_S = 20             # give up on a connection whose other end stopped answering, like athenad's keepalive
STATUS_WRITE_S = 30.0   # "last heard from Rivian" goes to flash at most this often

# A second subscription on the same websocket, to Rivian's vehicle topics: battery, range, tires and more for RiView
# (rivian_vehicle.py), on whenever the bridge runs. Errors on it never touch navigation.
# Probe (off unless /data/rivian/probe_topics exists): also logs which of those topics arrive, and how often. Original note:
# a second subscription on the same websocket to more of
# Rivian's vehicle topics, to see which ones stream while driving, for RiView's Details view. Only topic names,
# frame counts and payload sizes are logged, once a minute; never a value. Errors on it never touch navigation.
PROBE_FLAG = os.path.join(RIVIAN_DIR, "probe_topics")
PROBE_TOPICS = VEHICLE_TOPICS   # the vehicle data's own subscription, which the probe counts
PROBE_LOG_S = 60.0
PROBE_SHORT_S = 30.0   # two subscribed connections shorter than this with the probe on: the probe goes off this drive


def dead_link_sockopt() -> list[tuple[int, int, int]]:
  """Socket options that end a connection left behind by a network change (home wifi to the car's).
  Nothing tells us the old path is gone. Keepalive alone misses it: a resubscribe waiting for its
  ack stops the probes, and TCP then retries for about 15 minutes. TCP_USER_TIMEOUT covers that."""
  opts = [(socket.SOL_SOCKET, socket.SO_KEEPALIVE, 1)]
  for name, value in (("TCP_KEEPIDLE", 10), ("TCP_KEEPINTVL", 5), ("TCP_KEEPCNT", 2), ("TCP_USER_TIMEOUT", DEAD_LINK_S * 1000)):
    if hasattr(socket, name):   # not all on macOS
      opts.append((socket.IPPROTO_TCP, getattr(socket, name), value))
  return opts


def token_id(token: str) -> str:
  return hashlib.sha256(token.encode()).hexdigest()[:12]


def load_session(path: str = SESSION_FILE) -> dict[str, Any] | None:
  try:
    with open(path) as f:
      s = json.load(f)
    return s if s.get("user_session_token") and s.get("vehicle_id") else None
  except (OSError, ValueError):
    return None


def read_status(path: str = STATUS_FILE) -> dict[str, Any]:
  try:
    with open(path) as f:
      return json.load(f)
  except (OSError, ValueError):
    return {}


class StatusFile:
  """Small, log-safe status for the Developer menu and `rivian_setup.py status`."""

  def __init__(self, path: str = STATUS_FILE) -> None:
    self.path = path
    # keep Rivian's sign-out mark across drives so a dead token isn't retried every other drive
    self.data: dict[str, Any] = {k: v for k, v in read_status(path).items() if k == "signed_out_token"}

  def update(self, **kw: Any) -> None:
    if kw.get("state") == "listening":
      self.data.pop("signed_out_token", None)
    changed = any(self.data.get(k) != v for k, v in kw.items() if k != "last_frame_at")
    stale = time.time() - self.data.get("updated_at", 0) > STATUS_WRITE_S  # noqa: TID251 - wall-clock stamp shown to the user
    self.data.update(kw)
    if changed or ("last_frame_at" in kw and stale):
      self.data["updated_at"] = time.time()  # noqa: TID251 - wall-clock stamp shown to the user
      try:
        parent = os.path.dirname(self.path)
        if parent:
          os.makedirs(parent, exist_ok=True)
        tmp = self.path + ".tmp"
        with open(tmp, "w") as f:
          json.dump(self.data, f)
        os.replace(tmp, self.path)
      except OSError:
        pass


DRIVE_LOG_S = 60.0   # how often the drive's figures go to the log

class Bridge:
  def __init__(self, session: dict[str, Any], params: Any, log: Callable[..., None],
               status: StatusFile, ws_url: str = GRAPHQL_WEBSOCKET,
               clock: Callable[[], float] = time.monotonic, wall: Callable[[], float] = time.time,  # noqa: TID251 - see below
               sleep: Callable[[float], None] = time.sleep, probe: bool | None = None,
               vehicle: VehicleState | None = None, speed: Callable[[], float | None] | None = None) -> None:
    # two clocks: [clock] times the bridge itself (deadlines, backoff, the connect limit) and can't jump; [wall] is
    # compared with the epoch timestamps in Rivian's frames (the trip tracker's freshness checks) and shown to the user
    self.session = session
    self.tracker = TripTracker()
    self.writer = DestinationWriter(params)
    self.log = log
    self.status = status
    self.ws_url = ws_url
    self.clock = clock
    self.wall = wall
    self.sleep = sleep
    self._stop: Callable[[], bool] = lambda: False
    self.sub_id = str(uuid.uuid4())
    self.connects: list[float] = []
    self.attempt = 0
    self.last_desc: str | None = None
    self.last_stops: int | None = None
    self.probe = os.path.isfile(PROBE_FLAG) if probe is None else probe
    self.probe_id = str(uuid.uuid4())
    self.probe_counts: dict[str, list[int]] = {}   # topic -> [frames, payload characters], this minute
    self.nav_counts: dict[str, int] = {}           # navigation frames this minute, to compare against
    self.probe_since = self.clock()
    self.probe_short = 0
    # RiView's vehicle data, and the comma's speed (m/s) for each drive's distance; both None in most tests
    self.vehicle = vehicle
    self.speed = speed
    self.extra_on = True   # the second subscription; off for the drive after two short connections
    self._speed_at: float | None = None
    self._drive_logged_at: float | None = None

  # -- trip handling -----------------------------------------------------------

  def update(self) -> None:
    self.tracker.tick(self.wall())
    target = self.tracker.target()
    change = self.writer.apply(target)
    if change:
      self.log("rivian_bridge.destination", change=change)
    desc = target.describe() if target else "no trip"
    if desc != self.last_desc:
      self.last_desc = desc
      self.status.update(trip=desc)
    self.tick_vehicle()

  def tick_vehicle(self, force: bool = False) -> None:
    """this drive's distance from the comma's speed, and RiView's live file"""
    v = self.vehicle
    if v is None:
      return
    now = self.clock()
    if v.drives is not None and self.speed is not None:
      try:
        mps = self.speed()
      except Exception:
        mps = None
      if mps is not None and self._speed_at is not None:
        v.drives.add_distance(mps * min(now - self._speed_at, 2.0))
      self._speed_at = now
      v.drives.save(now, force=force)
      if self._drive_logged_at is None or now - self._drive_logged_at >= DRIVE_LOG_S:
        # once a minute: this drive's distance and energy, and what they're measured from (never a place)
        self._drive_logged_at = now
        d = v.drives
        self.log("rivian_bridge.drive", km=round(d.drive_km, 2), kwh=round(d.drive_kwh, 2), kept=len(d.done), **d.sources())
    v.write(now, force=force)

  def handle_text(self, ws: Any, text: str) -> str | None:
    """Returns "auth" when Rivian ends the session, "closed" when the subscription ends, or "next" on frame data."""
    try:
      msg = json.loads(text)
    except ValueError:
      return None
    if self.extra() and isinstance(msg, dict) and msg.get("id") == self.probe_id:
      self.handle_probe(msg)
      return None
    kind = msg.get("type")
    if kind == "ping":
      ws.send(json.dumps({"type": "pong"}))
    elif kind == "next":
      payload = msg.get("payload") or {}
      for err in payload.get("errors") or []:
        if isinstance(err, dict) and (err.get("extensions") or {}).get("code") == "UNAUTHENTICATED":
          return "auth"
        code = (err.get("extensions") or {}).get("code") if isinstance(err, dict) else None
        self.log("rivian_bridge.feed_error", error=str(code)[:40])
      frame = (payload.get("data") or {}).get("parallaxMessages")
      if frame:
        self.on_frame(frame)
        return "next"
    elif kind == "error":
      self.log("rivian_bridge.subscription_error")
      raw = msg.get("payload")
      errors = raw if isinstance(raw, list) else [raw] if isinstance(raw, dict) else []
      for err in errors:
        if isinstance(err, dict) and (err.get("extensions") or {}).get("code") == "UNAUTHENTICATED":
          return "auth"
      return "closed"
    elif kind == "complete" and msg.get("id") == self.sub_id:
      return "closed"
    return None

  def on_frame(self, frame: dict[str, Any]) -> None:
    if self.vehicle is not None:
      try:
        self.vehicle.on_trip(str(frame.get("rvm")), frame.get("payload") or "", self.wall())
      except Exception as err:  # the app's view of the trip never gets in navigation's way
        self.log("rivian_bridge.trip_view_failed", error=type(err).__name__)
    if self.probe:
      rvm = str(frame.get("rvm"))[:80]
      self.nav_counts[rvm] = self.nav_counts.get(rvm, 0) + 1
    try:
      result = decode_frame(frame)
    except (DecodeError, Exception) as err:  # a bad frame is skipped, never fatal
      self.log("rivian_bridge.decode_failed", error=type(err).__name__)
      return
    if result is None:
      return
    rvm, decoded = result
    now = self.wall()
    if rvm == TRIP_INFO:
      stops = len(decoded.get("waypoints") or [])
      if stops != self.last_stops:   # 0: Rivian says no trip is running
        self.last_stops = stops
        self.log("rivian_bridge.trip_info", stops=stops)
      note = self.tracker.on_trip_info(decoded, now)
      if note:
        self.log("rivian_bridge.skipped", note=note)
    else:
      self.tracker.on_progress(decoded, now)
    self.status.update(last_frame_at=now)
    self.update()

  # -- the vehicle data's subscription (and the probe that counts it) -----------

  def extra(self) -> bool:
    return self.extra_on and (self.probe or self.vehicle is not None)

  def probe_subscribe_msg(self) -> str:
    return json.dumps({"id": self.probe_id, "type": "subscribe", "payload": {
      "operationName": "ParallaxMessages", "query": SUBSCRIPTION_QUERY,
      "variables": {"vehicleId": self.session["vehicle_id"], "rvms": PROBE_TOPICS}}})

  def handle_probe(self, msg: dict[str, Any]) -> None:
    """A message for the probe's subscription: counted or logged, never passed on to navigation."""
    kind = msg.get("type")
    if kind == "next":
      payload = msg.get("payload") or {}
      for err in payload.get("errors") or []:
        code = (err.get("extensions") or {}).get("code") if isinstance(err, dict) else None
        self.log("rivian_bridge.probe_error", error=str(code)[:40])
      frame = (payload.get("data") or {}).get("parallaxMessages")
      if isinstance(frame, dict):
        count = self.probe_counts.setdefault(str(frame.get("rvm"))[:80], [0, 0])
        count[0] += 1
        count[1] += len(frame.get("payload") or "")
        if self.vehicle is not None:
          try:
            decoded = decode_vehicle_frame(frame)
            if decoded is not None:
              self.vehicle.on_vehicle(decoded[1], self.wall())
          except Exception as err:  # a bad frame is skipped, never fatal
            self.log("rivian_bridge.vehicle_decode_failed", error=type(err).__name__)
    elif kind in ("error", "complete"):
      raw = msg.get("payload")
      errors = raw if isinstance(raw, list) else [raw] if isinstance(raw, dict) else []
      codes = [str((e.get("extensions") or {}).get("code"))[:40] for e in errors if isinstance(e, dict)]
      self.log("rivian_bridge.probe_ended", kind=kind, errors=codes)

  def probe_flush(self, force: bool = False) -> None:
    """Once a minute: frames and payload sizes per topic since the last line (empty when nothing came)."""
    if not self.probe:
      return
    now = self.clock()
    if not force and now - self.probe_since < PROBE_LOG_S:
      return
    self.log("rivian_bridge.probe", seconds=round(now - self.probe_since),
             frames={k: v[0] for k, v in sorted(self.probe_counts.items())},
             chars={k: v[1] for k, v in sorted(self.probe_counts.items())},
             nav=dict(sorted(self.nav_counts.items())))
    self.probe_counts = {}
    self.nav_counts = {}
    self.probe_since = now

  # -- connection --------------------------------------------------------------

  def subscribe_msg(self) -> str:
    return json.dumps({"id": self.sub_id, "type": "subscribe", "payload": {
      "operationName": "ParallaxMessages", "query": SUBSCRIPTION_QUERY,
      "variables": {"vehicleId": self.session["vehicle_id"], "rvms": NAV_TOPICS}}})

  def connect_once(self) -> tuple[str, float]:
    """One websocket session. Returns (outcome, seconds it stayed subscribed).
    outcome: "auth", "rate_limited", "closed" or "error"."""
    self.sub_id = str(uuid.uuid4())
    started = self.clock()
    acked = False
    try:
      ws = websocket.create_connection(self.ws_url, subprotocols=["graphql-transport-ws"],
                                       header=[f"User-Agent: {USER_AGENT}"], timeout=ACK_TIMEOUT,
                                       sockopt=dead_link_sockopt())
    except Exception as err:
      self.log("rivian_bridge.connect_failed", error=type(err).__name__)
      return "error", 0.0
    try:
      ws.send(json.dumps({"type": "connection_init", "payload": {
        "client-name": APOLLO_CLIENT_NAME, "client-version": "1.13.0-1494",
        "dc-cid": f"m-ios-{uuid.uuid4()}", "u-sess": self.session["user_session_token"]}}))
      ws.settimeout(1.0)
      deadline = self.clock() + ACK_TIMEOUT
      last_data_rx = self.clock()
      while not self._stop():
        now = self.clock()
        if not acked and now > deadline:
          self.log("rivian_bridge.no_ack")
          return "error", 0.0
        try:
          opcode, data = ws.recv_data(control_frame=True)
        except websocket.WebSocketTimeoutException:
          opcode, data = None, b""
        except websocket.WebSocketConnectionClosedException:
          return "closed", (self.clock() - started) if acked else 0.0

        if opcode == websocket.ABNF.OPCODE_CLOSE:
          code = int.from_bytes(data[:2], "big") if len(data) >= 2 else None
          reason = data[2:].decode("utf-8", "replace") if len(data) > 2 else ""
          self.log("rivian_bridge.closed", code=code, reason=reason[:40])
          if reason == UNAUTHENTICATED or (code == FORBIDDEN and not acked):
            return "auth", 0.0
          if reason == RATE_LIMITED:
            return "rate_limited", 0.0
          return "closed", (self.clock() - started) if acked else 0.0
        if opcode == websocket.ABNF.OPCODE_TEXT:
          text = data.decode("utf-8", "replace")
          if not acked:
            try:
              if json.loads(text).get("type") == "connection_ack":
                acked = True
                last_data_rx = self.clock()
                ws.send(self.subscribe_msg())
                self.status.update(state="listening")
                self.log("rivian_bridge.subscribed")
                if self.extra():
                  self.probe_id = str(uuid.uuid4())
                  self.probe_since = self.clock()
                  ws.send(self.probe_subscribe_msg())
                  self.log("rivian_bridge.probe_subscribed", topics=len(PROBE_TOPICS))
                continue
            except ValueError:
              pass
          res = self.handle_text(ws, text)
          if res == "auth":
            return "auth", 0.0
          if res == "closed":
            return "closed", (self.clock() - started) if acked else 0.0
          if res == "next":
            last_data_rx = self.clock()

        if acked and self.clock() - last_data_rx > QUIET_RESUBSCRIBE:
          self.resubscribe(ws)   # Rivian replays the latest frames on subscribe
          last_data_rx = self.clock()
        self.update()
        self.probe_flush()
      return "closed", (self.clock() - started) if acked else 0.0
    except Exception as err:
      self.log("rivian_bridge.connection_lost", error=type(err).__name__)
      return "error", (self.clock() - started) if acked else 0.0
    finally:
      if acked:
        self.probe_flush(force=True)   # the part minute before the connection ended
      try:
        ws.close()
      except Exception:
        pass

  def resubscribe(self, ws: Any) -> None:
    """graphql-transport-ws: an id still in use can't be subscribed again (the server closes
    with 4409), so end the old subscription and start one with a new id."""
    ws.send(json.dumps({"id": self.sub_id, "type": "complete"}))
    self.sub_id = str(uuid.uuid4())
    ws.send(self.subscribe_msg())
    self.log("rivian_bridge.resubscribed")

  def backoff(self, outcome: str) -> float:
    if outcome == "rate_limited":
      base, cap = 30.0, 900.0
    else:
      base, cap = 5.0, 600.0
    delay = min(base * 2 ** self.attempt, cap) * random.uniform(0.8, 1.2)
    self.attempt += 1
    return delay

  def wait(self, seconds: float) -> None:
    end = self.clock() + seconds
    while self.clock() < end and not self._stop():
      self.update()     # keeps a pending cancel moving while offline
      self.sleep(min(1.0, max(end - self.clock(), 0)))

  def idle(self, stop: Callable[[], bool]) -> None:
    """Signed out by Rivian: never exit, or manager would restart us and we'd reconnect. A new sign-in applies next drive."""
    self._stop = stop
    while not stop():
      self.wait(60)

  def run(self, stop: Callable[[], bool] = lambda: False) -> None:
    self._stop = stop
    tid = token_id(self.session["user_session_token"])
    if read_status(self.status.path).get("signed_out_token") == tid:
      self.status.update(state="signed_out")
      self.log("rivian_bridge.signed_out_idle")
      return self.idle(stop)
    while not stop():
      now = self.clock()
      self.connects = [t for t in self.connects if now - t < 3600]
      if len(self.connects) >= CONNECTS_PER_HOUR:
        self.status.update(state="waiting (connect limit)")
        self.wait(self.connects[0] + 3600 - now)
        continue
      self.connects.append(now)
      self.status.update(state="connecting", connects_last_hour=len(self.connects))
      outcome, lasted = self.connect_once()
      if self.extra() and 0 < lasted < PROBE_SHORT_S and outcome != "auth":
        # in case Rivian ends connections over the vehicle subscription: navigation comes first
        self.probe_short += 1
        if self.probe_short >= 2:
          self.probe = False
          self.extra_on = False
          self.log("rivian_bridge.probe_disabled")
      if outcome == "auth":
        self.status.update(state="signed_out", signed_out_token=tid)
        self.log("rivian_bridge.signed_out")
        return self.idle(stop)
      if lasted > STEADY_S:
        self.attempt = 0
      delay = self.backoff(outcome)
      self.status.update(state=f"reconnecting ({outcome})")
      self.wait(delay)


def main() -> None:
  from openpilot.common.params import Params
  from openpilot.common.swaglog import cloudlog

  def log(event: str, **kw: Any) -> None:
    cloudlog.event(event, **kw)

  status = StatusFile()
  session = load_session()
  if session is None:
    status.update(state="no session")
    cloudlog.warning("rivian_bridge: no usable session in %s", RIVIAN_DIR)
    while True:
      time.sleep(60)
  # RiView's vehicle data, and each drive's distance from the comma's own speed
  from openpilot.cereal import messaging
  sm = messaging.SubMaster(["carState"])  # SubMaster's sockets are conflated: the newest carState

  def speed() -> float | None:
    sm.update(0)
    return float(sm["carState"].vEgo) if sm.seen["carState"] else None

  Bridge(session, Params(), log, status, vehicle=VehicleState(DriveLog()), speed=speed).run()


if __name__ == "__main__":
  main()
