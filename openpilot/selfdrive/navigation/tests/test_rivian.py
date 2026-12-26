"""Offline tests for the Rivian destination bridge. No network, no protobuf library."""

import base64
import json
import struct

import pytest

from openpilot.selfdrive.navigation import rivian_auth
from openpilot.selfdrive.navigation.rivian_feed import (
  TRIP_INFO, TRIP_PROGRESS, DestinationWriter, TripTracker, decode_frame,
)

NOW = 1_800_000_000.0


# ---- tiny protobuf writer for fixtures ----

def _varint(n: int) -> bytes:
  n &= (1 << 64) - 1
  out = b""
  while True:
    b = n & 0x7F
    n >>= 7
    if n:
      out += bytes([b | 0x80])
    else:
      return out + bytes([b])


def _key(num: int, wt: int) -> bytes:
  return _varint((num << 3) | wt)


def f_double(num: int, v: float) -> bytes:
  return _key(num, 1) + struct.pack("<d", v)


def f_int(num: int, v: int) -> bytes:
  return _key(num, 0) + _varint(v)


def f_bytes(num: int, v: bytes) -> bytes:
  return _key(num, 2) + _varint(len(v)) + v


def f_str(num: int, v: str) -> bytes:
  return f_bytes(num, v.encode())


def geo(lat: float, lon: float) -> bytes:
  return f_double(1, lat) + f_double(2, lon)


def place(lat, lon, name="Home", status=0, snapped=None) -> bytes:
  body = f_bytes(1, geo(lat, lon)) + f_int(3, status) + f_str(4, name) + f_str(5, "pid")
  if snapped:
    body += f_bytes(2, geo(*snapped))
  return f_bytes(1, body)   # WaypointWrapper.place


def charger(lat, lon, label="Rivian Adventure Network", status=0, system_added=False) -> bytes:
  body = f_str(1, "station") + f_str(2, label) + f_bytes(3, geo(lat, lon)) + f_int(12, int(system_added)) + f_int(17, status)
  return f_bytes(2, body)   # WaypointWrapper.charging_stop


def trip_info(*waypoints: bytes, trip_id="t1") -> bytes:
  trip = f_double(1, 12345.0) + b"".join(f_bytes(3, w) for w in waypoints)
  return f_str(1, trip_id) + f_bytes(3, trip)


def trip_progress(next_index: int) -> bytes:
  return f_int(3, next_index) + f_double(4, 1000.0)


def frame(rvm: str, raw: bytes, ts: float = NOW) -> dict:
  return {"rvm": rvm, "payload": base64.b64encode(raw).decode(), "timestamp": str(int(ts * 1000))}


class FakeParams:
  def __init__(self):
    self.store = {}

  def get(self, key):
    return self.store.get(key)

  def put(self, key, value, block=False):
    self.store[key] = value

  def remove(self, key):
    self.store.pop(key, None)


def feed(tracker, rvm, raw, ts=NOW, now=NOW):
  topic, decoded = decode_frame(frame(rvm, raw, ts))
  if topic == TRIP_INFO:
    return tracker.on_trip_info(decoded, now)
  tracker.on_progress(decoded, now)
  return None


# ---- decoder ----

def test_decode_place_and_charger():
  raw = trip_info(charger(45.1, -122.1, system_added=True, status=2), place(45.5, -122.6, name="Cabin", status=3))
  rvm, d = decode_frame(frame(TRIP_INFO, raw))
  assert rvm == TRIP_INFO and d["tripId"] == "t1" and d["timestamp"] == NOW
  c, p = d["waypoints"]
  assert c["type"] == "chargingStop" and c["isSystemAdded"] and c["status"] == "next_stop"
  assert c["latitude"] == pytest.approx(45.1) and c["label"] == "Rivian Adventure Network"
  assert p["type"] == "place" and p["name"] == "Cabin" and p["status"] == "future"


def test_decode_snapped_only_when_different():
  _, d = decode_frame(frame(TRIP_INFO, trip_info(place(45.5, -122.6, snapped=(45.501, -122.6)))))
  assert d["waypoints"][0]["snappedLatitude"] == pytest.approx(45.501)
  _, d = decode_frame(frame(TRIP_INFO, trip_info(place(45.5, -122.6, snapped=(45.5, -122.6)))))
  assert "snappedLatitude" not in d["waypoints"][0]


def test_decode_progress_and_other_topics():
  assert decode_frame(frame(TRIP_PROGRESS, trip_progress(2)))[1]["nextStopIndex"] == 2
  assert decode_frame({"rvm": "vehicle.something", "payload": ""}) is None


def test_decode_int32_negative_varint_and_iso_timestamp():
  assert decode_frame(frame(TRIP_PROGRESS, f_int(3, -1)))[1]["nextStopIndex"] == -1
  assert decode_frame(frame(TRIP_PROGRESS, _key(3, 0) + _varint(0xFFFFFFFF)))[1]["nextStopIndex"] == -1
  msg = {"rvm": TRIP_PROGRESS, "payload": base64.b64encode(trip_progress(1)).decode(),
         "timestamp": "2027-01-15T08:00:00Z"}
  assert decode_frame(msg)[1]["timestamp"] == pytest.approx(1_800_000_000.0)


# ---- next stop logic ----

def test_single_destination_and_cancel():
  t, p = TripTracker(), FakeParams()
  w = DestinationWriter(p)
  feed(t, TRIP_INFO, trip_info(place(45.5, -122.6)))
  assert "stop 1 of 1" in w.apply(t.target())
  assert p.store["NavDestination"] == {"latitude": 45.5, "longitude": -122.6}
  feed(t, TRIP_INFO, b"", ts=NOW + 10, now=NOW + 10)
  t.tick(NOW + 12)
  assert t.target() is not None          # waits 5 s: might be a change, not a cancel
  t.tick(NOW + 16)
  assert t.target() is None
  assert "cleared" in w.apply(t.target()) and "NavDestination" not in p.store


def test_change_destination_through_empty_frame():
  t, p = TripTracker(), FakeParams()
  w = DestinationWriter(p)
  feed(t, TRIP_INFO, trip_info(place(45.5, -122.6)))
  w.apply(t.target())
  feed(t, TRIP_INFO, b"", ts=NOW + 10, now=NOW + 10)
  feed(t, TRIP_INFO, trip_info(place(47.6, -122.3)), ts=NOW + 11, now=NOW + 11)
  t.tick(NOW + 20)
  w.apply(t.target())
  assert p.store["NavDestination"]["latitude"] == 47.6


def test_multi_stop_follows_next_stop_index():
  t, p = TripTracker(), FakeParams()
  w = DestinationWriter(p)
  feed(t, TRIP_INFO, trip_info(place(1.0, 1.0, "A"), charger(2.0, 2.0, system_added=True), place(3.0, 3.0, "B")))
  assert t.target().index == 0
  feed(t, TRIP_PROGRESS, trip_progress(1))
  tgt = t.target()
  assert tgt.kind == "chargingStop" and "charging stop 2 of 3" in w.apply(tgt)
  feed(t, TRIP_PROGRESS, trip_progress(9), ts=NOW + 1)   # out of range: keep the last good index
  assert t.target().index == 1


def test_mid_trip_charger_edit_accepts_slightly_older_progress_timestamp():
  t = TripTracker()
  feed(t, TRIP_INFO, trip_info(place(1.0, 1.0, "A"), place(3.0, 3.0, "B")), ts=NOW)
  feed(t, TRIP_PROGRESS, trip_progress(0), ts=NOW)
  # Rivian inserts a charging stop (trip_info at NOW + 10.5) and sends progress stamped NOW + 10.0
  feed(t, TRIP_INFO, trip_info(place(1.0, 1.0, "A"), charger(2.0, 2.0), place(3.0, 3.0, "B")),
       ts=NOW + 10.5, now=NOW + 11)
  feed(t, TRIP_PROGRESS, trip_progress(1), ts=NOW + 10.0, now=NOW + 11)
  assert t.target().index == 1


def test_status_fallback_without_progress():
  t = TripTracker()
  feed(t, TRIP_INFO, trip_info(place(1.0, 1.0, status=1), place(2.0, 2.0, status=2), place(3.0, 3.0, status=3)))
  assert t.target().index == 1
  t2 = TripTracker()
  feed(t2, TRIP_INFO, trip_info(place(1.0, 1.0, status=1), place(2.0, 2.0, status=0)))
  assert t2.target().index == 1


def test_reroute_same_stop_does_not_rewrite():
  t, p = TripTracker(), FakeParams()
  w = DestinationWriter(p)
  feed(t, TRIP_INFO, trip_info(place(45.5, -122.6)))
  w.apply(t.target())
  p.remove("NavDestination")             # navd cleared it on arrival
  feed(t, TRIP_INFO, trip_info(place(45.5, -122.6)), ts=NOW + 5)
  assert w.apply(t.target()) is None and "NavDestination" not in p.store


def test_new_trip_id_to_same_place_rewrites_after_manual_clear():
  t, p = TripTracker(), FakeParams()
  w = DestinationWriter(p)
  feed(t, TRIP_INFO, trip_info(place(45.5, -122.6), trip_id="t1"), ts=NOW)
  w.apply(t.target())
  p.remove("NavDestination")
  feed(t, TRIP_INFO, trip_info(place(45.5, -122.6), trip_id="t2"), ts=NOW + 10)
  assert w.apply(t.target()) is not None and p.store["NavDestination"]["latitude"] == 45.5


def test_progress_before_trip_info_is_buffered():
  t = TripTracker()
  feed(t, TRIP_PROGRESS, trip_progress(1), ts=NOW + 1, now=NOW + 1)
  feed(t, TRIP_INFO, trip_info(place(1.0, 1.0, "A"), place(2.0, 2.0, "B")), ts=NOW, now=NOW + 1)
  assert t.target().index == 1


def test_old_pending_progress_is_dropped_when_trip_arrives():
  t = TripTracker()
  feed(t, TRIP_PROGRESS, trip_progress(1), ts=NOW, now=NOW)
  feed(t, TRIP_INFO, trip_info(place(1.0, 1.0, "A"), place(2.0, 2.0, "B")), ts=NOW + 700, now=NOW + 700)
  assert t.target().index == 0


def test_zero_snapped_coords_fall_back_to_raw_location():
  t = TripTracker()
  feed(t, TRIP_INFO, trip_info(place(45.5, -122.6, snapped=(0.0, 0.0))))
  assert t.target() is not None and t.target().latitude == pytest.approx(45.5)


def test_unresolved_zero_waypoint_does_not_cancel_active_trip():
  t = TripTracker()
  feed(t, TRIP_INFO, trip_info(place(45.5, -122.6)), ts=NOW, now=NOW)
  note = feed(t, TRIP_INFO, trip_info(place(0.0, 0.0)), ts=NOW + 5, now=NOW + 5)
  assert note is not None
  t.tick(NOW + 20)
  assert t.target() is not None and t.target().latitude == pytest.approx(45.5)


def test_manual_destination_is_not_cleared():
  t, p = TripTracker(), FakeParams()
  w = DestinationWriter(p)
  feed(t, TRIP_INFO, trip_info(place(45.5, -122.6)))
  w.apply(t.target())
  p.put("NavDestination", {"latitude": 10.0, "longitude": 10.0})   # set by hand on the comma
  feed(t, TRIP_INFO, b"", ts=NOW + 10, now=NOW + 10)
  t.tick(NOW + 20)
  assert "left it" in w.apply(t.target())
  assert p.store["NavDestination"] == {"latitude": 10.0, "longitude": 10.0}


def test_stale_and_out_of_order_frames():
  t = TripTracker()
  feed(t, TRIP_INFO, trip_info(place(1.0, 1.0)), ts=NOW - 13 * 3600)
  assert t.target() is None
  feed(t, TRIP_INFO, trip_info(place(2.0, 2.0)), ts=NOW)
  feed(t, TRIP_INFO, trip_info(place(3.0, 3.0)), ts=NOW - 5)
  assert t.target().latitude == 2.0
  feed(t, TRIP_INFO, b"", ts=NOW - 300, now=NOW)       # old empty frame never clears
  t.tick(NOW + 60)
  assert t.target() is not None


def test_zero_coordinates_ignored():
  t = TripTracker()
  feed(t, TRIP_INFO, trip_info(place(0.0, 0.0)))
  assert t.target() is None


# ---- sign-in ----

class FakeHTTP:
  def __init__(self, replies, status_code=200):
    self.replies = list(replies)
    self.default_status = status_code
    self.sent = []

  def post(self, url, headers=None, timeout=None, json=None):
    self.sent.append((json["operationName"], json.get("variables"), dict(headers or {})))
    body = self.replies.pop(0)
    code = self.default_status

    class R:
      status_code = code

      def json(self_inner):
        return body
    return R()


def test_login_with_2fa_and_vehicles():
  http = FakeHTTP([
    {"data": {"createCsrfToken": {"csrfToken": "c", "appSessionToken": "a"}}},
    {"data": {"login": {"otpToken": "otp", "targetChannel": {"email": "w***@example.com"}}}},
    {"errors": [{"extensions": {"code": "GRAPHQL_VALIDATION_FAILED"}}]},
    {"data": {"loginWithOTPV2": {"userSessionToken": "TOKEN"}}},
    {"data": {"currentUser": {"vehicles": [{"id": "V1", "name": "R1S"}]}}},
  ])
  login = rivian_auth.RivianLogin(http)
  step = login.start(" w@example.com ", "pw")
  assert step.otp_needed and step.otp_sent_to == "w***@example.com"
  assert login.verify("123 456") == "TOKEN"
  assert login.vehicles("TOKEN") == [rivian_auth.Vehicle("V1", "R1S")]
  assert http.sent[1][1] == {"email": "w@example.com", "password": "pw"}
  assert http.sent[3][1]["otpCode"] == "123456"
  assert http.sent[4][2]["U-Sess"] == "TOKEN" and http.sent[1][2]["Csrf-Token"] == "c"


def test_login_errors_are_friendly():
  http = FakeHTTP([{"errors": [{"extensions": {"code": "GRAPHQL_VALIDATION_FAILED"}}]},
                   {"errors": [{"extensions": {"code": "RATE_LIMIT"}}]}])
  with pytest.raises(rivian_auth.RivianError) as e:
    rivian_auth.RivianLogin(http).start("a@b.c", "pw")
  assert "limiting" in rivian_auth.friendly_error(e.value)
  assert "pw" not in str(e.value)


def test_invalid_otp_reason_and_unrecognized_subreason_are_not_masked():
  http = FakeHTTP([
    {"data": {"createCsrfToken": {"csrfToken": "c", "appSessionToken": "a"}}},
    {"data": {"login": {"otpToken": "otp", "targetChannel": {"phone": "***1234"}}}},
    {"errors": [{"extensions": {"code": "BAD_USER_INPUT", "reason": "INVALID_OTP"}}]},
    {"errors": [{"extensions": {"code": "UNAUTHENTICATED", "reason": "WRONG_OTP_V2"}}]},
    {"errors": [{"extensions": {"code": "BAD_USER_INPUT", "reason": "OTP_EXPIRED_V2"}}]},
  ])
  login = rivian_auth.RivianLogin(http)
  login.start("a@b.c", "pw")
  with pytest.raises(rivian_auth.RivianError) as e1:
    login.verify("000000")
  assert "code" in rivian_auth.friendly_error(e1.value).lower() and rivian_auth.can_retry_otp(e1.value)
  with pytest.raises(rivian_auth.RivianError) as e2:
    login.verify("111111")
  assert "code" in rivian_auth.friendly_error(e2.value).lower() and rivian_auth.can_retry_otp(e2.value)
  with pytest.raises(rivian_auth.RivianError) as e3:
    login.verify("222222")
  assert "expired" in rivian_auth.friendly_error(e3.value).lower() and not rivian_auth.can_retry_otp(e3.value)


def test_http_429_without_errors_raises_rate_limit():
  http = FakeHTTP([{"message": "too many requests"}], status_code=429)
  with pytest.raises(rivian_auth.RivianError) as e:
    rivian_auth.RivianLogin(http).vehicles("TOKEN")
  assert e.value.code == "RATE_LIMIT"


def test_session_file_roundtrip(tmp_path, monkeypatch):
  monkeypatch.setattr(rivian_auth, "RIVIAN_DIR", str(tmp_path / "rivian"))
  monkeypatch.setattr(rivian_auth, "SESSION_FILE", str(tmp_path / "rivian" / "session.json"))
  monkeypatch.setattr(rivian_auth, "STATUS_FILE", str(tmp_path / "rivian" / "status.json"))
  assert rivian_auth.summary() == {"signed_in": False}
  rivian_auth.save_session("TOKEN", rivian_auth.Vehicle("V1", "R1S"))
  path = tmp_path / "rivian" / "session.json"
  assert oct(path.stat().st_mode & 0o777) == "0o600"
  s = rivian_auth.summary()
  assert s["signed_in"] and s["vehicle_name"] == "R1S" and "TOKEN" not in json.dumps(s)
  (tmp_path / "rivian" / "status.json").write_text(json.dumps({"state": "signed_out"}))
  assert rivian_auth.summary()["signed_out_by_rivian"]
  rivian_auth.sign_out()
  assert not path.exists()


def test_summary_ignores_stale_signed_out_token(tmp_path, monkeypatch):
  import hashlib
  monkeypatch.setattr(rivian_auth, "RIVIAN_DIR", str(tmp_path / "rivian"))
  monkeypatch.setattr(rivian_auth, "SESSION_FILE", str(tmp_path / "rivian" / "session.json"))
  monkeypatch.setattr(rivian_auth, "STATUS_FILE", str(tmp_path / "rivian" / "status.json"))
  rivian_auth.save_session("NEW_TOKEN", rivian_auth.Vehicle("V1", "R1S"))
  old_tid = hashlib.sha256(b"OLD_TOKEN").hexdigest()[:12]
  new_tid = hashlib.sha256(b"NEW_TOKEN").hexdigest()[:12]
  (tmp_path / "rivian" / "status.json").write_text(json.dumps({"state": "signed_out", "signed_out_token": old_tid}))
  assert not rivian_auth.summary()["signed_out_by_rivian"]
  (tmp_path / "rivian" / "status.json").write_text(json.dumps({"state": "signed_out", "signed_out_token": new_tid}))
  assert rivian_auth.summary()["signed_out_by_rivian"]


def test_switch_vehicle_keeps_token(tmp_path, monkeypatch):
  monkeypatch.setattr(rivian_auth, "RIVIAN_DIR", str(tmp_path / "rivian"))
  monkeypatch.setattr(rivian_auth, "SESSION_FILE", str(tmp_path / "rivian" / "session.json"))
  monkeypatch.setattr(rivian_auth, "STATUS_FILE", str(tmp_path / "rivian" / "status.json"))
  with pytest.raises(rivian_auth.RivianError):
    rivian_auth.account_vehicles(FakeHTTP([]))
  rivian_auth.save_session("TOKEN", rivian_auth.Vehicle("V1", "R1S"))
  http = FakeHTTP([{"data": {"currentUser": {"vehicles": [{"id": "V1", "name": "R1S"}, {"id": "V2", "name": "R2"}]}}}])
  cars = rivian_auth.account_vehicles(http)
  assert [c.name for c in cars] == ["R1S", "R2"] and http.sent[0][2]["U-Sess"] == "TOKEN"
  rivian_auth.set_vehicle(cars[1])
  sess = json.loads((tmp_path / "rivian" / "session.json").read_text())
  assert sess["user_session_token"] == "TOKEN" and sess["vehicle_id"] == "V2"
  assert oct((tmp_path / "rivian" / "session.json").stat().st_mode & 0o777) == "0o600"
  s = rivian_auth.summary()
  assert s["vehicle_name"] == "R2" and s["vehicle_id"] == "V2"


# ---- bridge ----

def test_bridge_uses_chosen_vehicle(tmp_path):
  from openpilot.selfdrive.navigation import rivian_bridge as rb
  sess_path = tmp_path / "session.json"
  sess_path.write_text(json.dumps({"user_session_token": "T1", "vehicle_id": "V2"}))
  params = FakeParams()
  b = rb.Bridge(rb.load_session(str(sess_path)), params, lambda *a, **k: None,
                rb.StatusFile(str(tmp_path / "status.json")), clock=lambda: NOW, wall=lambda: NOW, sleep=lambda s: None)
  assert json.loads(b.subscribe_msg())["payload"]["variables"]["vehicleId"] == "V2"
  feed(b.tracker, TRIP_INFO, trip_info(place(1.0, 1.0)))
  b.update()
  assert params.store.get("NavDestination")


def test_bridge_times_itself_on_the_monotonic_clock_and_ages_frames_on_the_wall_clock(tmp_path):
  from openpilot.selfdrive.navigation import rivian_bridge as rb
  sess_path = tmp_path / "session.json"
  sess_path.write_text(json.dumps({"user_session_token": "T1", "vehicle_id": "V1"}))
  mono = [100.0]
  b = rb.Bridge(rb.load_session(str(sess_path)), FakeParams(), lambda *a, **k: None,
                rb.StatusFile(str(tmp_path / "status.json")), clock=lambda: mono[0], wall=lambda: NOW - 86400 * 365,
                sleep=lambda s: mono.__setitem__(0, mono[0] + s))
  b.wait(3)  # a wall clock a year behind (unset at boot) doesn't stretch the wait
  assert mono[0] == pytest.approx(103.0)
  # frames are aged on the wall clock: with it valid, a frame from now is fresh and sets the destination
  b.wall = lambda: NOW
  feed(b.tracker, TRIP_INFO, trip_info(place(1.0, 1.0)))
  b.update()
  assert b.writer.params.store.get("NavDestination")


def test_status_file_keeps_signed_out_token_across_restarts(tmp_path):
  from openpilot.selfdrive.navigation import rivian_bridge as rb
  path = str(tmp_path / "status.json")
  rb.StatusFile(path).update(state="signed_out", signed_out_token="abc123")
  s2 = rb.StatusFile(path)
  s2.update(state="connecting")
  assert rb.read_status(path)["signed_out_token"] == "abc123"
  s2.update(state="listening")
  assert "signed_out_token" not in rb.read_status(path)


def test_resubscribe_rotates_sub_id(tmp_path):
  from openpilot.selfdrive.navigation import rivian_bridge as rb
  sent = []

  class FakeWS:
    def send(self, text):
      sent.append(json.loads(text))

  b = rb.Bridge({"user_session_token": "T1", "vehicle_id": "V1"}, FakeParams(), lambda *a, **k: None,
                rb.StatusFile(str(tmp_path / "status.json")), clock=lambda: NOW, wall=lambda: NOW, sleep=lambda s: None)
  old_id = b.sub_id
  b.resubscribe(FakeWS())
  assert sent[0] == {"id": old_id, "type": "complete"}
  assert b.sub_id != old_id
  assert sent[1]["type"] == "subscribe" and sent[1]["id"] == b.sub_id


def test_handle_text_dict_error_and_complete(tmp_path):
  from openpilot.selfdrive.navigation import rivian_bridge as rb
  b = rb.Bridge({"user_session_token": "T1", "vehicle_id": "V1"}, FakeParams(), lambda *a, **k: None,
                rb.StatusFile(str(tmp_path / "status.json")), clock=lambda: NOW, wall=lambda: NOW, sleep=lambda s: None)
  assert b.handle_text(None, json.dumps({"type": "error", "payload": {"extensions": {"code": "UNAUTHENTICATED"}}})) == "auth"
  assert b.handle_text(None, json.dumps({"type": "error", "payload": {"message": "boom"}})) == "closed"
  assert b.handle_text(None, json.dumps({"type": "complete", "id": b.sub_id})) == "closed"


def test_connection_gives_up_on_a_dead_link(tmp_path, monkeypatch):
  import socket
  from openpilot.selfdrive.navigation import rivian_bridge as rb
  seen = {}

  def connect(url, **kw):
    seen.update(kw)
    raise OSError

  monkeypatch.setattr(rb.websocket, "create_connection", connect)
  b = rb.Bridge({"user_session_token": "t", "vehicle_id": "v"}, FakeParams(), lambda e, **kw: None,
                rb.StatusFile(str(tmp_path / "status.json")))
  assert b.connect_once() == ("error", 0.0)
  with socket.socket() as s:
    for opt in seen["sockopt"]:
      s.setsockopt(*opt)
    assert s.getsockopt(socket.SOL_SOCKET, socket.SO_KEEPALIVE)
    if hasattr(socket, "TCP_USER_TIMEOUT"):
      # shorter than the resubscribe period, or each resubscribe would restart the wait
      assert 0 < s.getsockopt(socket.IPPROTO_TCP, socket.TCP_USER_TIMEOUT) < rb.QUIET_RESUBSCRIBE * 1000


def test_logs_what_rivian_sends_without_locations(tmp_path):
  from openpilot.selfdrive.navigation import rivian_bridge as rb
  logs = []
  b = rb.Bridge({"user_session_token": "t", "vehicle_id": "v"}, FakeParams(), lambda e, **kw: logs.append((e, kw)),
                rb.StatusFile(str(tmp_path / "status.json")), wall=lambda: NOW)

  def send(payload):
    b.handle_text(None, json.dumps({"type": "next", "payload": payload}))

  def trip(raw):
    send({"data": {"parallaxMessages": {"rvm": TRIP_INFO, "timestamp": str(NOW * 1000), "payload": base64.b64encode(raw).decode()}}})

  send({"errors": [{"message": "secret place", "extensions": {"code": "FORBIDDEN"}}]})
  trip(b"")
  trip(b"")
  trip(f_str(1, "id") + f_bytes(3, f_bytes(3, place(33.123, -97.456, "Home"))))
  assert [(e.split(".")[1], kw) for e, kw in logs[:3]] == [("feed_error", {"error": "FORBIDDEN"}), ("trip_info", {"stops": 0}), ("trip_info", {"stops": 1})]
  assert not any(x in str(logs) for x in ("33.1", "97.4", "Home", "secret"))


# ---- probe (off unless /data/rivian/probe_topics exists) ----

def _probe_bridge(tmp_path, logs, mono, probe=True):
  from openpilot.selfdrive.navigation import rivian_bridge as rb
  return rb.Bridge({"user_session_token": "t", "vehicle_id": "V9"}, FakeParams(), lambda e, **kw: logs.append((e, kw)),
                   rb.StatusFile(str(tmp_path / "status.json")), clock=lambda: mono[0], wall=lambda: NOW,
                   sleep=lambda s: mono.__setitem__(0, mono[0] + s), probe=probe)


def test_probe_is_off_without_the_flag_file(tmp_path, monkeypatch):
  from openpilot.selfdrive.navigation import rivian_bridge as rb
  monkeypatch.setattr(rb, "PROBE_FLAG", str(tmp_path / "probe_topics"))
  b = rb.Bridge({"user_session_token": "t", "vehicle_id": "v"}, FakeParams(), lambda *a, **k: None,
                rb.StatusFile(str(tmp_path / "status.json")))
  assert not b.probe
  (tmp_path / "probe_topics").write_text("")
  b = rb.Bridge({"user_session_token": "t", "vehicle_id": "v"}, FakeParams(), lambda *a, **k: None,
                rb.StatusFile(str(tmp_path / "status.json")))
  assert b.probe


def test_probe_subscribes_its_own_topics_for_the_chosen_vehicle(tmp_path):
  from openpilot.selfdrive.navigation import rivian_bridge as rb
  b = _probe_bridge(tmp_path, [], [0.0])
  msg = json.loads(b.probe_subscribe_msg())
  assert msg["id"] == b.probe_id != b.sub_id
  assert msg["payload"]["variables"] == {"vehicleId": "V9", "rvms": rb.PROBE_TOPICS}
  assert not set(rb.PROBE_TOPICS) & set(rb.NAV_TOPICS)


def test_probe_counts_frames_and_logs_no_values(tmp_path):
  logs, mono = [], [0.0]
  b = _probe_bridge(tmp_path, logs, mono)

  def probe(rvm, payload):
    return b.handle_text(None, json.dumps({"id": b.probe_id, "type": "next",
                                           "payload": {"data": {"parallaxMessages": {"rvm": rvm, "payload": payload}}}}))

  assert probe("dynamics.tires.state", "QUJD") is None   # never "next": the probe's frames don't count as navigation data
  probe("dynamics.tires.state", "QUJDRA==")
  probe("energy.high_voltage.battery_state", "secret-soc-81")
  # a navigation frame on the other subscription still goes to navigation, and is counted for comparison
  raw = trip_info(place(33.123, -97.456, "Home"))
  assert b.handle_text(None, json.dumps({"id": b.sub_id, "type": "next", "payload": {"data": {"parallaxMessages": {
    "rvm": TRIP_INFO, "timestamp": str(NOW * 1000), "payload": base64.b64encode(raw).decode()}}}})) == "next"
  b.probe_flush()
  assert not [e for e, _ in logs if e == "rivian_bridge.probe"]   # not yet a minute
  mono[0] = 61.0
  b.probe_flush()
  line = [kw for e, kw in logs if e == "rivian_bridge.probe"][-1]
  assert line == {"seconds": 61, "frames": {"dynamics.tires.state": 2, "energy.high_voltage.battery_state": 1},
                  "chars": {"dynamics.tires.state": 12, "energy.high_voltage.battery_state": 13}, "nav": {TRIP_INFO: 1}}
  assert not any(x in str(logs) for x in ("33.1", "97.4", "Home", "secret", "QUJD"))
  # the next minute starts from nothing, and an empty minute is still logged
  mono[0] = 122.0
  b.probe_flush()
  assert [kw for e, kw in logs if e == "rivian_bridge.probe"][-1] == {"seconds": 61, "frames": {}, "chars": {}, "nav": {}}


def test_probe_errors_never_end_navigation(tmp_path):
  logs = []
  b = _probe_bridge(tmp_path, logs, [0.0])
  assert b.handle_text(None, json.dumps({"id": b.probe_id, "type": "error",
                                         "payload": [{"message": "x", "extensions": {"code": "BAD_USER_INPUT"}}]})) is None
  assert b.handle_text(None, json.dumps({"id": b.probe_id, "type": "complete"})) is None
  assert b.handle_text(None, json.dumps({"id": b.probe_id, "type": "next",
                                         "payload": {"errors": [{"extensions": {"code": "FORBIDDEN"}}]}})) is None
  assert [e.split(".")[1] for e, _ in logs] == ["probe_ended", "probe_ended", "probe_error"]
  assert logs[0][1] == {"kind": "error", "errors": ["BAD_USER_INPUT"]}
  # navigation's own messages behave as before
  assert b.handle_text(None, json.dumps({"type": "complete", "id": b.sub_id})) == "closed"


def test_probe_goes_off_after_two_short_connections(tmp_path):
  logs, mono = [], [0.0]
  b = _probe_bridge(tmp_path, logs, mono)
  outcomes = iter([("closed", 5.0), ("closed", 0.0), ("closed", 8.0), ("closed", 500.0)])
  calls = []

  def connect_once():
    calls.append(b.probe)
    return next(outcomes)

  b.connect_once = connect_once
  b.run(stop=lambda: len(calls) >= 4)
  # an unsubscribed attempt (0 s) doesn't count; the second short one turns the probe off
  assert calls == [True, True, True, False]
  assert ("rivian_bridge.probe_disabled", {}) in logs


def test_without_the_probe_nothing_changes(tmp_path):
  logs, mono = [], [0.0]
  b = _probe_bridge(tmp_path, logs, mono, probe=False)
  assert b.handle_text(None, json.dumps({"id": b.probe_id, "type": "error", "payload": {"message": "boom"}})) == "closed"
  mono[0] = 120.0
  b.probe_flush(force=True)
  assert logs == [("rivian_bridge.subscription_error", {})]   # navigation's own handling, no probe lines


# ---- RiView's vehicle data on the bridge's second subscription ----

def test_bridge_feeds_vehicle_data_and_the_trip_to_the_live_file(tmp_path, monkeypatch):
  from openpilot.selfdrive.navigation import rivian_bridge as rb
  from openpilot.selfdrive.navigation import rivian_vehicle as rv
  live = str(tmp_path / "live.json")
  monkeypatch.setattr(rv, "LIVE_FILE", live)
  mono = [0.0]
  vehicle = rv.VehicleState(rv.DriveLog(str(tmp_path / "drives.json")))
  orig_write = vehicle.write
  vehicle.write = lambda now, path=live, force=False: orig_write(now, path, force)
  b = rb.Bridge({"user_session_token": "t", "vehicle_id": "V9"}, FakeParams(), lambda e, **kw: None,
                rb.StatusFile(str(tmp_path / "status.json")), clock=lambda: mono[0], wall=lambda: NOW,
                sleep=lambda s: None, vehicle=vehicle, speed=lambda: 20.0)
  assert b.extra() and not b.probe   # the vehicle subscription is on without the probe flag
  assert json.loads(b.probe_subscribe_msg())["payload"]["variables"]["rvms"] == rv.VEHICLE_TOPICS

  def vehicle_frame(rvm, raw):
    b.handle_text(None, json.dumps({"id": b.probe_id, "type": "next", "payload": {"data": {"parallaxMessages": {
      "rvm": rvm, "payload": base64.b64encode(raw).decode()}}}}))

  vehicle_frame(rv.BATTERY, f_bytes(1, f_double(1, 78.0) + f_double(2, 100.0)))
  vehicle_frame(rv.MASS, f_int(1, 3315))
  vehicle_frame(rv.MASS, b"\xff")   # garbage is skipped
  b.tick_vehicle()
  mono[0] = 1.5
  vehicle_frame(rv.BATTERY, f_bytes(1, f_double(1, 77.9) + f_double(2, 99.9)))
  # a navigation frame reaches navigation and the app's view of the trip
  raw = trip_info(place(39.75, -105.0, "Denver"))
  assert b.handle_text(None, json.dumps({"id": b.sub_id, "type": "next", "payload": {"data": {"parallaxMessages": {
    "rvm": TRIP_INFO, "timestamp": str(NOW * 1000), "payload": base64.b64encode(raw).decode()}}}})) == "next"
  b.tick_vehicle(force=True)
  data = json.load(open(live))
  assert data["soc"] == 77.9 and data["massKg"] == 3315
  assert data["driveKm"] == 0.03 and data["driveKwh"] == 0.1   # 20 m/s for 1.5 s
  assert data["trip"]["stops"][0]["name"] == "Denver"
  assert b.writer.params.store.get("NavDestination")


def test_without_vehicle_data_or_probe_there_is_no_second_subscription(tmp_path):
  from openpilot.selfdrive.navigation import rivian_bridge as rb
  b = rb.Bridge({"user_session_token": "t", "vehicle_id": "v"}, FakeParams(), lambda *a, **k: None,
                rb.StatusFile(str(tmp_path / "status.json")), probe=False)
  assert not b.extra()
  b.tick_vehicle()   # nothing to do
