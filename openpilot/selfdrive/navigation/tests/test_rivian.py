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
    tracker.on_trip_info(decoded, now)
  else:
    tracker.on_progress(decoded, now)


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


# ---- next stop logic ----

def test_single_destination_and_cancel():
  t, w, p = TripTracker(), None, FakeParams()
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
  def __init__(self, replies):
    self.replies = list(replies)
    self.sent = []

  def post(self, url, headers=None, timeout=None, json=None):
    self.sent.append((json["operationName"], json.get("variables"), dict(headers or {})))
    body = self.replies.pop(0)

    class R:
      status_code = 200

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


def test_bridge_follows_vehicle_switch_and_new_sign_in(tmp_path):
  from openpilot.selfdrive.navigation import rivian_bridge as rb
  sess_path = tmp_path / "session.json"
  sess_path.write_text(json.dumps({"user_session_token": "T1", "vehicle_id": "V1"}))
  clock = [NOW]
  params = FakeParams()
  logs = []
  b = rb.Bridge(rb.load_session(str(sess_path)), params, lambda e, **kw: logs.append(e),
                rb.StatusFile(str(tmp_path / "status.json")), clock=lambda: clock[0],
                sleep=lambda s: clock.__setitem__(0, clock[0] + s), session_path=str(sess_path))
  feed(b.tracker, TRIP_INFO, trip_info(place(1.0, 1.0)))
  b.update()
  assert params.store.get("NavDestination")
  # same session: nothing happens
  clock[0] += 10
  assert not b.session_changed()
  # switch vehicle in the menu: old car's destination is cleared, new vehicle is used
  sess_path.write_text(json.dumps({"user_session_token": "T1", "vehicle_id": "V2"}))
  clock[0] += 10
  assert b.session_changed()
  assert b.session["vehicle_id"] == "V2" and json.loads(b.subscribe_msg())["payload"]["variables"]["vehicleId"] == "V2"
  assert params.store.get("NavDestination") is None
  # signed out by Rivian: idles, then wakes on a new sign-in
  b.status.update(signed_out_token=rb.token_id("T1"))
  sess_path.write_text(json.dumps({"user_session_token": "T2", "vehicle_id": "V2"}))
  calls = []
  def fake_connect():
    calls.append(b.session["user_session_token"])
    return "closed", 0.0
  b.connect_once = fake_connect
  b.run(stop=lambda: len(calls) >= 1)
  assert calls == ["T2"] and "rivian_bridge.session_changed" in logs


def test_recv_timeout_sleeps_until_something_is_due(tmp_path, monkeypatch):
  from openpilot.selfdrive.navigation import rivian_bridge
  monkeypatch.setattr(rivian_bridge, "IDLE_WAKE_S", 5.0)
  clock = [1000.0]
  b = rivian_bridge.Bridge({"vehicle_id": "V1", "user_session_token": "T"}, FakeParams(), lambda *a, **k: None,
                           rivian_bridge.StatusFile(str(tmp_path / "status.json")), clock=lambda: clock[0],
                           session_path=str(tmp_path / "session.json"))
  assert b.recv_timeout(acked=False) == 1.0
  assert b.recv_timeout(acked=True) == rivian_bridge.SESSION_CHECK_S   # next session check is 5 s out
  clock[0] += 4.0
  assert abs(b.recv_timeout(acked=True) - 1.0) < 1e-9
  b.tracker.clear_at = clock[0] + 0.3      # a cancel waiting to be confirmed wakes it sooner
  assert abs(b.recv_timeout(acked=True) - 0.3) < 1e-9
  b.tracker.clear_at = clock[0] - 1        # overdue: tiny wait, never zero or negative
  assert b.recv_timeout(acked=True) == 0.05
