import json
import math
from types import SimpleNamespace as NS

import numpy as np
import pytest

from openpilot.selfdrive.ui.sunnypilot.post_drive import recorder as rec
from openpilot.selfdrive.ui.sunnypilot.post_drive.recorder import Drive, DriveRecorder, GearShifter, MADSState, Mode, read_efficiency

HZ = 10
LAT, LON = 30.0, -97.0


class Sim:
  """Feeds a recorder what the UI's SubMaster would hold"""
  def __init__(self, monkeypatch):
    self.recorder = DriveRecorder()
    self.now = 100 * 10**9
    self.x = self.y = 0.0
    self.gps = True
    self.offset = (0.0, 0.0)
    monkeypatch.setattr(rec, "latest_gps_source", lambda sm: "gpsLocationExternal" if self.gps else None)
    monkeypatch.setattr(rec, "read_efficiency", lambda *_: None)

  def drive(self, seconds, v, mode=Mode.YOU, heading=0.0):
    for _ in range(round(seconds * HZ)):
      self.now += 10**9 // HZ
      self.x += v / HZ * math.sin(heading)
      self.y += v / HZ * math.cos(heading)
      self.step(v, mode)
    return self

  def step(self, v=0.0, mode=Mode.YOU, gear=GearShifter.drive):
    steer = mode in (Mode.ENGAGED, Mode.STEERING)
    lat = LAT + math.degrees((self.y + self.offset[1]) / 6371000)
    lon = LON + math.degrees((self.x + self.offset[0]) / 6371000 / math.cos(math.radians(LAT)))
    data = {"carState": NS(vEgo=v, gearShifter=gear), "selfdriveState": NS(enabled=mode in (Mode.ENGAGED, Mode.SPEED)),
            "selfdriveStateSP": NS(mads=NS(available=True, enabled=steer, state=MADSState.enabled if steer else MADSState.disabled)),
            "gpsLocationExternal": NS(latitude=lat, longitude=lon, horizontalAccuracy=3.0)}

    class SM(dict):
      updated = {"carState": True}
      logMonoTime = {"carState": self.now, "gpsLocationExternal": self.now}
    self.recorder.update(True, SM(data))

  def shift_to_park(self, seconds=2.0) -> Drive | None:
    for _ in range(round(seconds * HZ)):
      self.now += 10**9 // HZ
      self.step(gear=GearShifter.park)
    return self.recorder.take()

  def park(self) -> Drive | None:
    self.recorder.update(False, None)
    return self.recorder.take()


@pytest.fixture
def sim(monkeypatch):
  return Sim(monkeypatch)


def test_distance_time_and_who_drove(sim):
  d = sim.drive(60, 0).drive(100, 10).drive(200, 20, Mode.ENGAGED).drive(50, 20, Mode.STEERING).drive(20, 10).drive(60, 0).park()
  assert d.distance == pytest.approx(6200, rel=.01)
  assert d.duration == pytest.approx(370, abs=3)  # without sitting in the truck before and after
  end = d.at_end
  assert end["engaged"] == pytest.approx(4000, rel=.02)
  assert end["steering"] == pytest.approx(1000, rel=.03)
  assert end["longest"] == pytest.approx(5000, rel=.02)
  assert sum(end[m.name.lower()] for m in Mode) == pytest.approx(d.distance)
  assert end["takeovers"] == 0  # only to park


def test_takeovers(sim):
  sim.drive(60, 20, Mode.ENGAGED).drive(10, 20).drive(60, 20, Mode.ENGAGED).drive(60, 20)
  assert sim.park().at_end["takeovers"] == 2  # drove on for over a kilometer after the last one


def test_dropping_to_steering_only_is_no_takeover(sim):
  d = sim.drive(60, 20, Mode.ENGAGED).drive(20, 10, Mode.STEERING).drive(60, 20, Mode.ENGAGED).park()
  assert d.at_end["takeovers"] == 0
  assert d.at_end["longest"] == pytest.approx(d.distance)


def test_paused_steering_is_the_driver():
  mads = NS(available=True, enabled=True, state=MADSState.paused)
  assert rec.drive_mode(NS(enabled=False), mads) == Mode.YOU
  assert rec.drive_mode(NS(enabled=True), NS(available=False, enabled=False, state=MADSState.disabled)) == Mode.ENGAGED


def test_not_a_drive(sim):
  assert sim.drive(300, 0).park() is None
  assert DriveRecorder().take() is None


def test_taken_once_and_starts_over(sim):
  assert sim.drive(60, 10).park() is not None
  assert sim.recorder.take() is None
  assert sim.drive(30, 10).park().distance == pytest.approx(300, rel=.05)


def test_ends_in_park(sim):
  d = sim.drive(60, 10).drive(5, 0).shift_to_park()
  assert d.distance == pytest.approx(600, rel=.02)
  assert sim.recorder.parked
  assert sim.shift_to_park(60) is None  # once
  assert sim.park() is None  # and not again when the truck turns off


def test_park_before_driving_or_for_a_moment(sim):
  assert sim.shift_to_park(60) is None
  assert sim.drive(60, 10).shift_to_park(0.5) is None
  assert sim.drive(1, 0).recorder.take() is None
  assert not sim.recorder.parked


def test_driving_on_continues_the_drive(sim):
  first = sim.drive(60, 10).shift_to_park()
  second = sim.drive(60, 10, Mode.ENGAGED).shift_to_park()
  assert first.distance == pytest.approx(600, rel=.02)
  assert second.distance == pytest.approx(1200, rel=.02)


def test_not_taken_before_driving_on(sim):
  sim.drive(60, 10)
  for _ in range(20):
    sim.now += 10**9 // HZ
    sim.step(gear=GearShifter.park)
  sim.drive(1, 5)
  assert sim.recorder.take() is None


def test_turned_off_without_park(sim):
  assert sim.drive(60, 10).park() is not None


def test_ui_stall_is_counted_up_to_a_limit(sim):
  sim.drive(60, 10)
  sim.now += 4 * 10**9
  sim.drive(60, 10)
  sim.now += 1000 * 10**9
  assert sim.drive(60, 10).park().distance == pytest.approx(1800 + 40 + 50, rel=.01)


def test_route_matches_the_drive(sim):
  d = sim.drive(100, 20).drive(100, 20, heading=math.pi / 2).park()
  assert d.route is not None and len(d.route) == len(d.s) - d.route_start
  assert d.route[-1] - d.route[0] == pytest.approx([2000, 2000], rel=.03)


@pytest.mark.parametrize("missing, shown", [(5, True), (20, True), (60, False), (200, False)])
def test_route_needs_most_of_the_drive(sim, missing, shown):
  sim.gps = False
  sim.drive(missing, 20)
  sim.gps = True
  assert (sim.drive(200 - missing, 20).park().route is not None) == shown


def test_gps_jump_is_ignored(sim):
  sim.drive(60, 20)
  sim.offset = (5000.0, 0.0)
  sim.drive(2, 20)
  sim.offset = (0.0, 0.0)
  assert abs(sim.drive(60, 20).park().route[:, 0]).max() < 5


def test_wrong_first_fixes_are_dropped(sim):
  sim.offset = (90000.0, 0.0)
  sim.drive(4, 20)
  sim.offset = (0.0, 0.0)
  assert np.ptp(sim.drive(200, 20).park().route[:, 0]) < 5


def test_across_the_date_line():
  s = np.linspace(0, 1000, 11)
  lon = (179.996 + np.linspace(0, 0.008, 11) + 180) % 360 - 180
  route, _ = rec.build_route(s, s, np.zeros(11), lon)
  assert np.ptp(route[:, 0]) == pytest.approx(889, abs=5)


class TestEfficiency:
  @pytest.fixture
  def path(self, tmp_path):
    return tmp_path / "drives.json"

  def write(self, path, km, kwh):
    path.write_text(json.dumps({"done": [], "current": {"km": km, "kwh": kwh}}))
    return str(path)

  def test_read(self, path):
    assert read_efficiency(None, 20000, self.write(path, 19.5, 5.0)) == pytest.approx(19.5 / 1.609344 / 5)

  def test_other_drive_or_nonsense(self, path):
    assert read_efficiency(None, 20000, str(path)) is None  # no Rivian connection
    self.write(path, 19.5, 5.0)
    assert read_efficiency(path.stat().st_mtime_ns, 20000, str(path)) is None  # from the drive before
    assert read_efficiency(None, 90000, str(path)) is None
    assert read_efficiency(None, 2000, self.write(path, 2.0, 0.5)) is None  # too short to be right
    assert read_efficiency(None, 20000, self.write(path, 19.5, 0.0)) is None
    path.write_text("{")
    assert read_efficiency(None, 20000, str(path)) is None
