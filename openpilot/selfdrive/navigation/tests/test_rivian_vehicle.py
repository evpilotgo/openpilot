"""Offline tests for RiView's Rivian vehicle data (rivian_vehicle.py). No network, no protobuf library: the fixtures
are written field by field, with the field numbers of rivian-python-client 2.9.2's .proto files."""

import base64
import json
import struct

import pytest

from openpilot.selfdrive.navigation import rivian_vehicle as rv
from openpilot.selfdrive.navigation.rivian_feed import TRIP_INFO, TRIP_PROGRESS

NOW = 1_800_000_000.0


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


def f_float(num: int, v: float) -> bytes:
  return _key(num, 5) + struct.pack("<f", v)


def f_int(num: int, v: int) -> bytes:
  return _key(num, 0) + _varint(v)


def f_bytes(num: int, v: bytes) -> bytes:
  return _key(num, 2) + _varint(len(v)) + v


def f_str(num: int, v: str) -> bytes:
  return f_bytes(num, v.encode())


def ts(secs: int) -> bytes:
  return f_int(1, secs)


def geo(lat: float, lon: float) -> bytes:
  return f_double(1, lat) + f_double(2, lon)


def frame(rvm: str, raw: bytes) -> dict:
  return {"rvm": rvm, "payload": base64.b64encode(raw).decode(), "timestamp": str(int(NOW * 1000))}


def test_battery_and_range():
  raw = f_bytes(1, f_double(1, 78.4) + f_double(2, 101.6)) + f_bytes(2, f_float(1, -6) + f_float(2, -4.2) + f_float(3, -7.7)) + f_int(4, 2)
  assert rv.decode_battery(raw) == {"soc": 78.4, "capacityKwh": 101.6, "packKwh": 79.65,
                                     "cellAvgC": -6.0, "cellMaxC": -4.2, "cellMinC": -7.7, "coldPower": True}
  assert rv.decode_range(f_int(1, 388) + f_int(2, 2) + f_int(3, 3)) == {"rangeKm": 388, "rangeThreshold": "low", "rangeColdImpact": "yes"}
  assert rv.decode_low_voltage(f_int(1, 1)) == {"lowVoltage": "normal"}
  assert rv.decode_cold_weather(f_int(1, 60) + f_int(3, 48)) == {"coldRangeKm": 48}


def test_efficiency_mass_and_mode():
  raw = f_int(1, 310) + b"".join(f_bytes(3, f_int(1, i) + f_int(2, 300 + i)) for i in (3, 1, 2))
  assert rv.decode_efficiency(raw) == {"whPerKm": 310, "rivianHistoryWhPerKm": [301, 302, 303]}
  assert rv.decode_mass(f_int(1, 3315)) == {"massKg": 3315}
  assert rv.decode_drive_mode(f_int(1, 9) + f_int(9, 1)) == {"driveMode": "conserve", "limitedAccelCold": False, "limitedRegenCold": True}
  assert rv.decode_drive_mode(f_int(1, 2)) == {"driveMode": "allPurpose", "limitedAccelCold": False, "limitedRegenCold": False}


def test_tires():
  def tire(pos, bar, status):
    return f_bytes(2, f_int(1, pos) + f_int(2, status) + f_double(3, bar))
  raw = f_int(1, 1) + tire(1, 3.31, 1) + tire(2, 2.9, 3) + tire(3, 3.3, 1) + tire(4, 3.25, 1)
  assert rv.decode_tires(raw) == {"tires": {"fl": {"status": "normal", "bar": 3.31}, "fr": {"status": "low", "bar": 2.9},
                                            "rl": {"status": "normal", "bar": 3.3}, "rr": {"status": "normal", "bar": 3.25}}}
  assert rv.decode_tires(f_int(1, 1)) == {}   # no readings: nothing, rather than empty tires


def test_cabin_odometer_and_the_rest():
  assert rv.decode_cabin(f_float(2, 1.1) + f_float(3, 20.5) + f_float(4, 21)) == {"outsideC": 1.1, "insideC": 20.5, "setC": 21.0}
  assert rv.decode_odometer(f_int(1, 29615)) == {"odometerKm": 29615}
  assert rv.decode_brake_fluid(f_int(1, 2)) == {"brakeFluidLow": True}
  assert rv.decode_trailer(f_int(1, 3)) == {"trailer": "brakes"}
  assert rv.decode_trailer(b"") == {"trailer": "none"}


def test_software_update():
  def deployment(category, installed, target=None):
    body = f_int(1, category) + f_bytes(2, f_str(1, installed))
    if target:
      body += f_bytes(4, f_bytes(2, f_str(1, target)))
    return f_bytes(1, body)
  assert rv.decode_ota(deployment(2, "maps") + deployment(1, "2026.48.0", "2026.50.1")) == \
    {"softwareInstalled": "2026.48.0", "softwareAvailable": "2026.50.1"}
  assert rv.decode_ota(deployment(1, "2026.48.0", "2026.48.0")) == {"softwareInstalled": "2026.48.0", "softwareAvailable": None}


def test_vehicle_frames_by_topic():
  assert rv.decode_vehicle_frame(frame(rv.MASS, f_int(1, 3000))) == (rv.MASS, {"massKg": 3000})
  assert rv.decode_vehicle_frame(frame(TRIP_INFO, b"")) is None   # navigation is rivian_feed's
  assert rv.decode_vehicle_frame(frame("some.other.topic", b"")) is None
  assert set(rv.VEHICLE_TOPICS) == set(rv._DECODERS)


def test_polyline():
  # Google's documented example
  assert rv.decode_polyline("_p~iF~ps|U_ulLnnqC_mqNvxq`@") == [(38.5, -120.2), (40.7, -120.95), (43.252, -126.453)]
  assert len(rv.thin([(float(i), 0.0) for i in range(1000)], 400)) == 400


def _trip() -> bytes:
  charger = f_str(2, "Salina") + f_bytes(3, geo(38.8, -97.6)) + f_double(4, 1440) + f_double(6, 22) + f_double(8, 70) + \
            f_bytes(10, ts(1798151440)) + f_bytes(11, ts(1798150000)) + f_int(17, 2)
  place = f_bytes(1, geo(39.75, -105.0)) + f_int(3, 3) + f_str(4, "Denver Union Station") + f_double(7, 41) + f_double(8, 180000) + \
          f_bytes(9, ts(1798170000))
  leg = f_str(4, "_p~iF~ps|U_ulLnnqC_mqNvxq`@") + f_bytes(9, f_int(1, 2) + f_int(3, 4))
  trip = f_double(1, 650000) + f_double(2, 25000) + f_bytes(3, f_bytes(2, charger)) + f_bytes(3, f_bytes(1, place)) + \
         f_bytes(4, leg) + f_double(6, 41) + f_str(10, "_p~iF~ps|U_ulLnnqC_mqNvxq`@")
  return f_str(1, "abc") + f_bytes(3, trip) + f_bytes(7, f_double(2, 240))


def test_trip_for_the_app():
  view = rv.TripView()
  assert view.to_app() is None
  view.on_frame(TRIP_INFO, base64.b64encode(_trip()).decode())
  progress = f_bytes(1, ts(1798150000)) + f_bytes(2, ts(1798170000)) + f_int(3, 0) + f_double(4, 61000) + f_double(5, 2640) + \
             f_bytes(6, f_bytes(1, geo(38.5, -120.2)))
  view.on_frame(TRIP_PROGRESS, base64.b64encode(progress).decode())
  app = view.to_app()
  assert [s["kind"] for s in app["stops"]] == ["charger", "place"]
  assert app["stops"][0] == {"kind": "charger", "name": "Salina", "lat": 38.8, "lon": -97.6, "chargeMin": 24.0, "arriveSoc": 22.0,
                             "leaveSoc": 70.0, "departure": 1798151440.0, "arrival": 1798150000.0, "status": "next"}
  assert app["stops"][1]["name"] == "Denver Union Station" and app["stops"][1]["soc"] == 41.0 and app["stops"][1]["rangeKm"] == 180.0
  assert app["nextEta"] == 1798150000.0 and app["finalEta"] == 1798170000.0
  assert app["legRemainingKm"] == 61.0 and app["legRemainingS"] == 2640.0
  assert app["fasterSavesS"] == 240.0 and app["finalSoc"] == 41.0
  assert app["incidentsAhead"][0]["kind"] == "construction" and app["incidentsAhead"][0]["km"] > 500
  assert app["outline"] == [[38.5, -120.2], [40.7, -120.95], [43.252, -126.453]]
  # an empty trip (cancelled) ends it
  view.on_frame(TRIP_INFO, base64.b64encode(f_str(1, "abc")).decode())
  assert view.to_app() is None


def test_incidents_behind_the_truck_are_dropped():
  leg = {"polyline": "_p~iF~ps|U_ulLnnqC_mqNvxq`@", "incidents": [(0, "crash"), (2, "police")]}
  assert [i["kind"] for i in rv.incidents_ahead(leg, (40.7, -120.95))] == ["police"]
  assert [i["kind"] for i in rv.incidents_ahead(leg, None)] == ["crash", "police"]


def test_drive_log(tmp_path):
  path = str(tmp_path / "drives.json")
  log = rv.DriveLog(path)
  log.on_pack_energy(100.0)
  log.add_distance(8000)
  log.on_pack_energy(99.0)
  log.on_pack_energy(99.2)   # regen: some energy back
  log.add_distance(2000)
  log.on_pack_energy(97.5)
  assert log.to_app() == {"driveKm": 10.0, "driveKwh": 2.5, "drives": []}
  log.save(NOW, force=True)
  # the next start finishes the saved drive
  log2 = rv.DriveLog(path)
  assert log2.to_app() == {"driveKm": 0.0, "driveKwh": 0.0, "drives": [{"km": 10.0, "kwh": 2.5}]}
  # short drives aren't kept, and only the last ten are
  log2.add_distance(1000)
  log2.on_pack_energy(50.0)
  log2.on_pack_energy(49.8)
  log2.save(NOW, force=True)
  log3 = rv.DriveLog(path)
  assert len(log3.done) == 1
  log3.done = [{"km": 5.0, "kwh": 1.0}] * 10
  log3.add_distance(5000)
  log3.on_pack_energy(80.0)
  log3.on_pack_energy(79.0)
  log3.save(NOW, force=True)
  assert len(rv.DriveLog(path).done) == 10


def test_drive_log_survives_a_bad_file(tmp_path):
  path = tmp_path / "drives.json"
  path.write_text("not json")
  assert rv.DriveLog(str(path)).done == []


def test_a_charge_during_a_drive_does_not_count_as_driving_backwards(tmp_path):
  log = rv.DriveLog(str(tmp_path / "d.json"))
  log.on_pack_energy(60.0)
  log.on_pack_energy(59.0)
  log.on_pack_energy(70.0)   # charged
  log.on_pack_energy(69.5)
  assert log.used_kwh == pytest.approx(1.5)


def test_live_file(tmp_path):
  path = str(tmp_path / "live.json")
  state = rv.VehicleState(rv.DriveLog(str(tmp_path / "d.json")))
  state.on_vehicle({"soc": 78.4, "packKwh": 101.6}, NOW)
  state.on_vehicle({"massKg": 3315}, NOW + 1)
  assert state.write(10.0, path)
  assert not state.write(10.5, path)   # at most once a second
  data = rv.read_live(path)
  assert data["v"] == 1 and data["at"] == NOW + 1 and data["soc"] == 78.4 and data["massKg"] == 3315
  assert data["trip"] is None and data["drives"] == [] and data["driveKm"] == 0.0
  assert rv.read_live(str(tmp_path / "missing.json")) is None


def test_the_live_file_has_no_location_unless_a_trip_is_running(tmp_path):
  path = str(tmp_path / "live.json")
  state = rv.VehicleState()
  state.on_vehicle(rv.decode_odometer(f_int(1, 100)), NOW)
  state.write(0.0, path, force=True)
  text = open(path).read()
  assert "lat" not in text and "lon" not in text
  json.loads(text)


def test_without_the_comma_speed_the_odometer_gives_the_distance(tmp_path):
  log = rv.DriveLog(str(tmp_path / "d.json"))
  log.on_odometer(29600)
  log.on_pack_energy(100.0)
  log.on_odometer(29612)
  log.on_pack_energy(97.0)
  assert log.to_app()["driveKm"] == 12.0 and log.to_app()["driveKwh"] == 3.0
  assert log.sources() == {"speed": False, "odometer": True, "pack": True, "soc": False}
  # the comma's speed, when it comes through, is the finer measure
  log.add_distance(11800)
  assert log.to_app()["driveKm"] == 11.8


def test_without_the_pack_energy_the_charge_gives_the_energy(tmp_path):
  log = rv.DriveLog(str(tmp_path / "d.json"))
  # 400 km of range at 300 Wh/km with 80 % left: a 150 kWh pack
  log.on_soc(80.0, None, 400, 300)
  log.add_distance(20000)
  log.on_soc(78.0, None, 390, 300)
  assert log.pack_size_kwh == pytest.approx(150.0)
  assert log.to_app()["driveKwh"] == 3.0
  assert log.sources()["soc"] and not log.sources()["pack"]


def test_the_energy_is_the_charge_used_times_the_pack_size(tmp_path):
  # Gerry's truck, 2026-12-26: pack_energy 119.8 at 69 %, the size of the pack rather than what's left
  log = rv.DriveLog(str(tmp_path / "d.json"))
  state = rv.VehicleState(log)
  state.on_vehicle(rv.decode_battery(f_bytes(1, f_double(1, 69.0) + f_double(2, 119.8))), NOW)
  assert state.fields["packKwh"] == pytest.approx(82.66) and state.fields["capacityKwh"] == 119.8
  state.on_vehicle(rv.decode_battery(f_bytes(1, f_double(1, 66.5) + f_double(2, 119.7))), NOW)   # the size moves a hair
  log.add_distance(16000)
  assert log.drive_kwh == pytest.approx(2.5 / 100 * 119.7)
  assert log.sources() == {"speed": True, "odometer": False, "pack": False, "soc": True}
  assert 3.0 < log.to_app()["driveKm"] / log.to_app()["driveKwh"] < 8.0   # about 3.3 mi/kWh, not 20 to 200


def test_drives_no_rivian_could_do_are_dropped(tmp_path):
  path = tmp_path / "drives.json"
  # what the first build saved: energy from the pack size's wobble
  path.write_text(json.dumps({"done": [{"km": 40.0, "kwh": 0.11}, {"km": 30.0, "kwh": 9.0}],
                              "current": {"km": 15.0, "kwh": 0.4}}))
  assert rv.DriveLog(str(path)).done == [{"km": 30.0, "kwh": 9.0}]


def test_the_bridge_logs_the_drive_once_a_minute(tmp_path):
  from openpilot.selfdrive.navigation import rivian_bridge as rb
  logs = []
  mono = [0.0]
  vehicle = rv.VehicleState(rv.DriveLog(str(tmp_path / "d.json")))
  vehicle.write = lambda now, path=None, force=False: True
  b = rb.Bridge({"user_session_token": "t", "vehicle_id": "V"}, None, lambda e, **kw: logs.append((e, kw)),
                rb.StatusFile(str(tmp_path / "s.json")), clock=lambda: mono[0], vehicle=vehicle, speed=lambda: 10.0)
  for t in range(125):
    mono[0] = float(t)
    b.tick_vehicle()
  drive = [kw for e, kw in logs if e == "rivian_bridge.drive"]
  assert len(drive) == 3
  assert drive[-1]["km"] == 1.2 and drive[-1]["speed"] and not drive[-1]["odometer"]
  assert set(drive[-1]) == {"km", "kwh", "kept", "speed", "odometer", "pack", "soc"}
