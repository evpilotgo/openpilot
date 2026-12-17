#!/usr/bin/env python3
"""rivian_bridge: set the comma's nav destination from the Rivian's own navigation.

Runs onroad (see process_config: navigation on + /data/rivian/session.json present).
Listens to the Rivian's navigation feed in Rivian's cloud over one websocket, works out
the stop the car is driving to next (place or charging stop), and writes it to the
NavDestination param that navd routes to. Clears it when the Rivian's trip is cancelled,
but only if the destination is still the one this process set.

Needs internet on the comma while driving (navd needs it too) and a Rivian session
made once with rivian_setup.py over SSH. Uses only what openpilot already ships
(websocket_client); nothing to install.

Never logs coordinates, place names or the session token.
"""

from __future__ import annotations

import hashlib
import json
import os
import random
import time
import uuid
from typing import Any
from collections.abc import Callable

import websocket  # websocket_client, already used by athenad

from openpilot.selfdrive.navigation.rivian_feed import (
  APOLLO_CLIENT_NAME, GRAPHQL_WEBSOCKET, NAV_TOPICS, RIVIAN_DIR, SESSION_FILE, STATUS_FILE,
  SUBSCRIPTION_QUERY, TRIP_INFO, USER_AGENT, DecodeError, DestinationWriter, TripTracker, decode_frame,
)

ACK_TIMEOUT = 15.0
QUIET_RESUBSCRIBE = 60.0     # rivian-python-client resubscribes after a quiet minute; so do we
CONNECTS_PER_HOUR = 20
UNAUTHENTICATED = "Unauthenticated"
RATE_LIMITED = "Rate limited"
FORBIDDEN = 4403
SESSION_CHECK_S = 5.0        # how often a running drive looks for a vehicle switch or new sign-in
IDLE_WAKE_S = 1.0            # with nothing pending, the socket loop wakes at least this often
FRAME_TIME_WRITE_S = 30.0    # "last heard from Rivian" goes to flash at most this often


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
    self.data: dict[str, Any] = {}

  def update(self, **kw: Any) -> None:
    changed = any(self.data.get(k) != v for k, v in kw.items() if k != "last_frame_at")
    stale = time.time() - self.data.get("updated_at", 0) > FRAME_TIME_WRITE_S  # noqa: TID251 - wall-clock stamp shown to the user
    self.data.update(kw)
    if changed or ("last_frame_at" in kw and stale):
      self.data["updated_at"] = time.time()  # noqa: TID251 - wall-clock stamp shown to the user
      try:
        os.makedirs(os.path.dirname(self.path), exist_ok=True)
        tmp = self.path + ".tmp"
        with open(tmp, "w") as f:
          json.dump(self.data, f)
        os.replace(tmp, self.path)
      except OSError:
        pass


class Bridge:
  def __init__(self, session: dict[str, Any], params: Any, log: Callable[..., None],
               status: StatusFile, ws_url: str = GRAPHQL_WEBSOCKET,
               clock: Callable[[], float] = time.monotonic, sleep: Callable[[float], None] = time.sleep,
               session_path: str = SESSION_FILE) -> None:
    self.session = session
    self.session_path = session_path
    self.tracker = TripTracker()
    self.writer = DestinationWriter(params)
    self.log = log
    self.status = status
    self.ws_url = ws_url
    self.clock = clock
    self.sleep = sleep
    self.sub_id = str(uuid.uuid4())
    self.connects: list[float] = []
    self.attempt = 0
    self.last_desc: str | None = None
    self.next_session_check = clock() + SESSION_CHECK_S
    try:
      self.session_mtime: int | None = os.stat(session_path).st_mtime_ns
    except OSError:
      self.session_mtime = None

  # -- session ----------------------------------------------------------------

  def session_changed(self) -> bool:
    """Picks up a vehicle switch or a new sign-in from the Developer menu mid-drive."""
    now = self.clock()
    if now < self.next_session_check:
      return False
    self.next_session_check = now + SESSION_CHECK_S
    try:
      mtime = os.stat(self.session_path).st_mtime_ns
    except OSError:
      mtime = None
    if mtime == self.session_mtime:
      return False
    self.session_mtime = mtime
    new = load_session(self.session_path)
    if new is None or (new["vehicle_id"], new["user_session_token"]) == \
       (self.session["vehicle_id"], self.session["user_session_token"]):
      return False
    self.session = new
    self.tracker = TripTracker()
    self.last_desc = None
    self.update()     # clears the old vehicle's destination if the comma still has it
    self.log("rivian_bridge.session_changed")
    return True

  # -- trip handling -----------------------------------------------------------

  def update(self) -> None:
    now = self.clock()
    self.tracker.tick(now)
    target = self.tracker.target()
    change = self.writer.apply(target)
    if change:
      self.log("rivian_bridge.destination", change=change)
    desc = target.describe() if target else "no trip"
    if desc != self.last_desc:
      self.last_desc = desc
      self.status.update(trip=desc)

  def handle_text(self, ws: Any, text: str) -> str | None:
    """Returns "auth" when Rivian says the session is no longer valid."""
    try:
      msg = json.loads(text)
    except ValueError:
      return None
    kind = msg.get("type")
    if kind == "ping":
      ws.send(json.dumps({"type": "pong"}))
    elif kind == "next":
      payload = msg.get("payload") or {}
      for err in payload.get("errors") or []:
        if ((err or {}).get("extensions") or {}).get("code") == "UNAUTHENTICATED":
          return "auth"
      frame = (payload.get("data") or {}).get("parallaxMessages")
      if frame:
        self.on_frame(frame)
    elif kind == "error":
      self.log("rivian_bridge.subscription_error")
      for err in msg.get("payload") or []:
        if ((err or {}).get("extensions") or {}).get("code") == "UNAUTHENTICATED":
          return "auth"
    return None

  def on_frame(self, frame: dict[str, Any]) -> None:
    try:
      result = decode_frame(frame)
    except (DecodeError, Exception) as err:  # a bad frame is skipped, never fatal
      self.log("rivian_bridge.decode_failed", error=type(err).__name__)
      return
    if result is None:
      return
    rvm, decoded = result
    now = self.clock()
    if rvm == TRIP_INFO:
      note = self.tracker.on_trip_info(decoded, now)
      if note:
        self.log("rivian_bridge.skipped", note=note)
    else:
      self.tracker.on_progress(decoded, now)
    self.status.update(last_frame_at=time.time())  # noqa: TID251 - wall-clock stamp shown to the user
    self.update()

  # -- connection --------------------------------------------------------------

  def subscribe_msg(self) -> str:
    return json.dumps({"id": self.sub_id, "type": "subscribe", "payload": {
      "operationName": "ParallaxMessages", "query": SUBSCRIPTION_QUERY,
      "variables": {"vehicleId": self.session["vehicle_id"], "rvms": NAV_TOPICS}}})

  def connect_once(self) -> tuple[str, float]:
    """One websocket session. Returns (outcome, seconds it stayed subscribed).
    outcome: "auth", "rate_limited", "closed" or "error"."""
    started = self.clock()
    acked = False
    try:
      ws = websocket.create_connection(self.ws_url, subprotocols=["graphql-transport-ws"],
                                       header=[f"User-Agent: {USER_AGENT}"], timeout=ACK_TIMEOUT)
    except Exception as err:
      self.log("rivian_bridge.connect_failed", error=type(err).__name__)
      return "error", 0.0
    try:
      ws.send(json.dumps({"type": "connection_init", "payload": {
        "client-name": APOLLO_CLIENT_NAME, "client-version": "1.13.0-1494",
        "dc-cid": f"m-ios-{uuid.uuid4()}", "u-sess": self.session["user_session_token"]}}))
      ws.settimeout(1.0)
      deadline = self.clock() + ACK_TIMEOUT
      last_rx = self.clock()
      while True:
        now = self.clock()
        if not acked and now > deadline:
          self.log("rivian_bridge.no_ack")
          return "error", 0.0
        ws.settimeout(self.recv_timeout(acked))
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
          last_rx = self.clock()
          text = data.decode("utf-8", "replace")
          if not acked:
            try:
              if json.loads(text).get("type") == "connection_ack":
                acked = True
                ws.send(self.subscribe_msg())
                self.status.update(state="listening")
                self.log("rivian_bridge.subscribed")
                continue
            except ValueError:
              pass
          if self.handle_text(ws, text) == "auth":
            return "auth", 0.0
        elif opcode is not None:
          last_rx = self.clock()

        if acked and self.clock() - last_rx > QUIET_RESUBSCRIBE:
          ws.send(self.subscribe_msg())   # Rivian replays the latest frames on subscribe
          last_rx = self.clock()
        self.update()
        if self.session_changed():
          return "switched", (self.clock() - started) if acked else 0.0
    except Exception as err:
      self.log("rivian_bridge.connection_lost", error=type(err).__name__)
      return "error", (self.clock() - started) if acked else 0.0
    finally:
      try:
        ws.close()
      except Exception:
        pass

  def recv_timeout(self, acked: bool) -> float:
    """How long the socket may sleep: until the next thing that needs a look, at most IDLE_WAKE_S."""
    if not acked:
      return 1.0
    now = self.clock()
    wake = min(self.next_session_check, now + IDLE_WAKE_S)
    if self.tracker.clear_at is not None:
      wake = min(wake, self.tracker.clear_at)
    return min(max(wake - now, 0.05), IDLE_WAKE_S)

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
    while self.clock() < end:
      self.update()     # keeps a pending cancel moving while offline
      if self.session_changed():
        return
      self.sleep(min(1.0, max(end - self.clock(), 0)))

  def idle(self, stop: Callable[[], bool]) -> None:
    """Signed out by Rivian: never exit (manager would restart us and we'd reconnect).
    Wakes up when the Developer menu saves a new sign-in."""
    current = self.session
    while not stop() and self.session is current:
      self.wait(60)

  def run(self, stop: Callable[[], bool] = lambda: False) -> None:
    while not stop():
      tid = token_id(self.session["user_session_token"])
      if read_status(self.status.path).get("signed_out_token") == tid:
        self.status.update(state="signed_out")
        self.log("rivian_bridge.signed_out_idle")
        self.idle(stop)
        continue
      now = self.clock()
      self.connects = [t for t in self.connects if now - t < 3600]
      if len(self.connects) >= CONNECTS_PER_HOUR:
        self.status.update(state="waiting (connect limit)")
        self.wait(self.connects[0] + 3600 - now)
        continue
      self.connects.append(now)
      self.status.update(state="connecting", connects_last_hour=len(self.connects))
      outcome, lasted = self.connect_once()
      if outcome == "switched":
        self.attempt = 0
        continue
      if outcome == "auth":
        self.status.update(state="signed_out", signed_out_token=tid)
        self.log("rivian_bridge.signed_out")
        continue      # the top of the loop idles until a new sign-in
      if lasted > 300:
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
  Bridge(session, Params(), log, status).run()


if __name__ == "__main__":
  main()
