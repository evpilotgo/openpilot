"""The drives of the last days, for "this week". Totals only: when a drive ended, how far, how long and who drove. The time
zone is the only trace of where."""
import json
import os
import time
from dataclasses import dataclass
from datetime import date, datetime, timedelta, timezone, tzinfo
from zoneinfo import ZoneInfo

from openpilot.common.swaglog import cloudlog
from openpilot.common.time_helpers import system_time_valid
from openpilot.common.utils import atomic_write
from openpilot.selfdrive.ui.sunnypilot.post_drive.recorder import Drive, Mode

HISTORY_FILE = "/data/post_drive/drives.json"
KEEP_DAYS = 14
DAYS = 7

# The device's clock is UTC, so which day it is comes from where the truck is. Roughly where the time zones meet, west to
# east. Only the day depends on it.
ZONES = ((-141.0, "America/Anchorage"), (-114.5, "America/Los_Angeles"), (-102.0, "America/Denver"), (-86.5, "America/Chicago"),
         (-67.5, "America/New_York"), (-52.0, "America/Halifax"))
ALASKA_SOUTH = 54.5
DEFAULT_ZONE = "America/Chicago"


def zone_at(lat: float, lon: float) -> str:
  if 24 < lat < 72 and -170 < lon < -52:
    if lat > ALASKA_SOUTH and lon < -130:
      return "America/Anchorage"
    return next(name for east, name in ZONES[1:] if lon < east)
  hours = round(lon / 15)
  return f"Etc/GMT{-hours:+d}" if hours else "Etc/GMT"  # those are named the other way round


def load_zone(name: str) -> tzinfo:
  try:
    return ZoneInfo(name)
  except Exception:  # no time zone data
    return timezone(timedelta(hours=-6))


@dataclass
class Week:
  days: list[date]  # Sunday to Saturday
  today: int  # which of them
  by_day: list[dict[Mode, float]]  # m
  drives: int
  duration: float
  takeovers: int
  longest: float

  @property
  def by_mode(self) -> dict[Mode, float]:
    return {m: sum(day[m] for day in self.by_day) for m in Mode}

  @property
  def distance(self) -> float:
    return sum(self.by_mode.values())


class History:
  def __init__(self, path: str = HISTORY_FILE):
    self._path = path

  def _load(self) -> tuple[list[dict], str]:
    try:
      with open(self._path) as f:
        data = json.load(f)
      drives = [d for d in data["drives"] if len(d["m"]) == len(Mode) and all(isinstance(d[k], int | float) for k in ("end", "s", "takeovers", "longest"))]
      return drives, str(data["zone"])
    except FileNotFoundError:
      return [], DEFAULT_ZONE
    except (OSError, ValueError, KeyError, TypeError):
      cloudlog.exception("post_drive.history_unreadable")
      return [], DEFAULT_ZONE

  def save(self, key: str, drive: Drive, position: tuple[float, float] | None) -> None:
    """key is the same when a drive goes on after Park: then it's replaced"""
    if not system_time_valid():
      return
    drives, zone = self._load()
    now = time.time()  # noqa: TID251
    if position is not None:
      zone = zone_at(*position)
    end = drive.at_end
    drives = [d for d in drives if d.get("key") != key and now - KEEP_DAYS * 86400 < d["end"] < now + 86400]
    drives.append({"key": key, "end": round(now), "s": round(end["duration"], 1), "takeovers": end["takeovers"], "longest": round(end["longest"]),
                   "m": [round(end[m.name.lower()]) for m in Mode]})
    os.makedirs(os.path.dirname(self._path), exist_ok=True)
    with atomic_write(self._path, overwrite=True) as f:
      json.dump({"zone": zone, "drives": drives}, f)

  def week(self) -> Week | None:
    """Since Sunday. None without drives or when the clock isn't set"""
    if not system_time_valid():
      return None
    drives, name = self._load()
    zone = load_zone(name)
    today = datetime.fromtimestamp(time.time(), zone).date()  # noqa: TID251
    since_sunday = (today.weekday() + 1) % DAYS
    days = [today + timedelta(days=i - since_sunday) for i in range(DAYS)]
    by_day = [dict.fromkeys(Mode, 0.0) for _ in days]
    recent = [(d, day) for d in drives if (day := datetime.fromtimestamp(d["end"], zone).date()) in days]
    if not recent:
      return None
    for d, day in recent:
      for m in Mode:
        by_day[days.index(day)][m] += d["m"][m]
    return Week(days, since_sunday, by_day, len(recent), sum(d["s"] for d, _ in recent), sum(d["takeovers"] for d, _ in recent),
                max(d["longest"] for d, _ in recent))
