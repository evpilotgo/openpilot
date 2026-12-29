import json
from datetime import UTC, date, datetime

import numpy as np
import pytest

from openpilot.selfdrive.ui.sunnypilot.post_drive import history as hist
from openpilot.selfdrive.ui.sunnypilot.post_drive.history import History, zone_at
from openpilot.selfdrive.ui.sunnypilot.post_drive.recorder import Drive, Mode

AUSTIN = (30.27, -97.74)


def drive(km: float, mode=Mode.ENGAGED) -> Drive:
  return Drive(np.array([0.0, 60.0, 120.0]), np.array([0.0, km * 500, km * 1000]), np.array([mode, mode, mode]))


@pytest.fixture
def clock(monkeypatch):
  class Clock:
    valid = True

    def set(self, *utc):
      monkeypatch.setattr(hist.time, "time", lambda: datetime(*utc, tzinfo=UTC).timestamp())
  c = Clock()
  monkeypatch.setattr(hist, "system_time_valid", lambda: c.valid)
  c.set(2026, 12, 28, 18)
  return c


@pytest.fixture
def history(tmp_path):
  return History(str(tmp_path / "post_drive" / "drives.json"))


def test_empty(history, clock):
  assert history.week() is None


def test_adds_up(history, clock):
  clock.set(2026, 12, 27, 18)
  history.save("a", drive(10), AUSTIN)
  clock.set(2026, 12, 28, 18)
  history.save("b", drive(5), AUSTIN)
  history.save("c", drive(3, Mode.YOU), None)
  week = history.week()
  assert (week.days[0], week.days[-1], week.today) == (date(2026, 12, 27), date(2027, 1, 2), 1)
  assert [round(sum(d.values())) for d in week.by_day] == [10000, 8000, 0, 0, 0, 0, 0]
  assert week.by_mode[Mode.ENGAGED] == 15000 and week.by_mode[Mode.YOU] == 3000
  assert (week.drives, week.duration, week.longest) == (3, 360, 10000)


def test_going_on_after_park_replaces_the_drive(history, clock):
  history.save("a", drive(5), AUSTIN)
  history.save("a", drive(9), AUSTIN)
  assert history.week().drives == 1
  assert history.week().distance == 9000


def test_an_evening_drive_is_on_that_day(history, clock):
  clock.set(2026, 12, 29, 3)  # 9 pm on the 28th in Austin
  history.save("a", drive(5), AUSTIN)
  week = history.week()
  assert week.days[week.today] == date(2026, 12, 28)
  assert sum(week.by_day[week.today].values()) == 5000


def test_starts_over_on_sunday(history, clock):
  clock.set(2026, 12, 26, 18)  # Saturday
  history.save("a", drive(10), AUSTIN)
  assert history.week().today == 6
  clock.set(2026, 12, 27, 18)
  history.save("b", drive(5), AUSTIN)
  week = history.week()
  assert (week.today, week.drives, week.distance) == (0, 1, 5000)


def test_old_drives_go(history, clock):
  clock.set(2026, 12, 1)
  history.save("a", drive(5), AUSTIN)
  clock.set(2026, 12, 28, 18)
  assert history.week() is None
  history.save("b", drive(5), AUSTIN)
  with open(history._path) as f:
    assert [d["key"] for d in json.load(f)["drives"]] == ["b"]


def test_never_where(history, clock):
  history.save("a", drive(5), AUSTIN)
  with open(history._path) as f:
    data = f.read()
  assert "30.2" not in data and "97.7" not in data


def test_clock_not_set(history, clock):
  clock.valid = False
  history.save("a", drive(5), AUSTIN)
  assert history.week() is None


@pytest.mark.parametrize("content", ["", "{", "[]", '{"drives": [{}], "zone": "x"}', '{"drives": [{"m": [1], "end": 1}]}'])
def test_broken_file_starts_over(history, clock, tmp_path, content):
  (tmp_path / "post_drive").mkdir()
  (tmp_path / "post_drive" / "drives.json").write_text(content)
  assert history.week() is None
  history.save("a", drive(5), AUSTIN)
  assert history.week().drives == 1


@pytest.mark.parametrize("lat, lon, zone", [
  (*AUSTIN, "America/Chicago"), (40.7, -74.0, "America/New_York"), (33.7, -84.4, "America/New_York"), (41.9, -87.6, "America/Chicago"),
  (39.7, -105.0, "America/Denver"), (37.8, -122.4, "America/Los_Angeles"), (49.3, -123.1, "America/Los_Angeles"), (61.2, -149.9, "America/Anchorage"),
  (52.5, 13.4, "Etc/GMT-1"), (51.5, 0.0, "Etc/GMT")])
def test_zones(lat, lon, zone):
  assert zone_at(lat, lon) == zone
  assert hist.load_zone(zone) is not None
