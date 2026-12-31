"""Records the drive in progress for the screen shown after it: speed, who was driving, and where.

Kept in memory only, and the next drive replaces it. Nothing is sent anywhere. Only its totals are saved, see history.py.
"""
import json
import math
import os
import uuid
from dataclasses import dataclass, field
from enum import IntEnum

import numpy as np

from opendbc.car.structs import car

from openpilot.cereal import custom
from openpilot.common.constants import CV
from openpilot.common.swaglog import cloudlog
from openpilot.selfdrive.navigation.helpers import latest_gps_source

GearShifter = car.CarState.GearShifter
MADSState = custom.ModularAssistiveDrivingSystem.ModularAssistiveDrivingSystemState

SAMPLE_TIME = 1.0  # s
MAX_GAP = 5.0  # s without carState that are still counted, at the last speed
MOVING = 0.3  # m/s
MIN_DISTANCE = 30.0  # m, less isn't a drive: the truck was only switched on
PARK_TIME = 1.0  # s in Park before the drive counts as over
MOVED_AGAIN = 2.0  # m after which parking once more ends the drive once more
PARKING_DISTANCE = 500.0  # m, taking over this close to the end is arriving, not a takeover

GPS_MAX_ERROR = 50.0  # m
GPS_JUMP = 100.0  # m a fix may be further away than the truck can have driven
GPS_MAX_REJECTED = 5  # jumps in a row: then it's the earlier fixes that were wrong
ROUTE_MIN_FIXES = 5
ROUTE_MIN_COVERAGE = 0.8  # of the distance that has to have GPS for the route to be shown
ROUTE_MAX_HOLE = 0.25  # of the distance, the longest part without GPS that is drawn as a straight line
ROUTE_MIN_SIZE = 100.0  # m across

DRIVES_FILE = "/data/rivian/drives.json"  # written by rivian_bridge
EFFICIENCY_RANGE = (0.5, 6.0)  # mi/kWh
EFFICIENCY_MIN_KM = 3.2  # as in rivian_vehicle: shorter drives are too rough


class Mode(IntEnum):
  YOU = 0
  ENGAGED = 1
  STEERING = 2  # MADS: openpilot steers, the driver has the pedals
  SPEED = 3  # the other way round


def drive_mode(ss, mads) -> Mode:
  steering = (mads.enabled and mads.state != MADSState.paused) if mads.available else ss.enabled
  if ss.enabled:
    return Mode.ENGAGED if steering else Mode.SPEED
  return Mode.STEERING if steering else Mode.YOU


@dataclass
class Drive:
  """A finished drive, one entry per sample. The first entry is the start, with no time or distance."""
  t: np.ndarray  # s
  s: np.ndarray  # m driven
  mode: np.ndarray  # who drove from the sample before to this one
  route: np.ndarray | None = None  # x east, y north, m, from route_start on
  route_start: int = 0
  mi_per_kwh: float | None = None
  takeovers: np.ndarray = field(default_factory=lambda: np.empty(0, int))  # samples

  def __post_init__(self):
    self.ds = np.diff(self.s, prepend=self.s[0])
    self.takeovers = find_takeovers(self.s, self.mode)
    stretch, self._longest = 0.0, np.zeros(len(self.s))
    for i, ds in enumerate(self.ds):
      stretch = stretch + ds if self.mode[i] != Mode.YOU else 0.0
      self._longest[i] = max(self._longest[i - 1] if i else 0.0, stretch)
    self._by_mode = {m: np.cumsum(np.where(self.mode == m, self.ds, 0.0)) for m in Mode}

  @property
  def distance(self) -> float:
    return float(self.s[-1])

  @property
  def duration(self) -> float:
    return float(self.t[-1])

  def at(self, i: int) -> dict[str, float]:
    """The stats up to a sample, so they can count up along the drive"""
    return {"distance": float(self.s[i]), "duration": float(self.t[i]), "longest": float(self._longest[i]),
            "takeovers": int(np.count_nonzero(self.takeovers <= i)),
            **{m.name.lower(): float(self._by_mode[m][i]) for m in Mode}}

  @property
  def at_end(self) -> dict[str, float]:
    return self.at(len(self.s) - 1)

  def modes(self) -> list[Mode]:
    """the ones that drove, most helpful first"""
    return [m for m in (Mode.ENGAGED, Mode.STEERING, Mode.SPEED, Mode.YOU) if self._by_mode[m][-1] > 0]


def find_takeovers(s: np.ndarray, mode: np.ndarray) -> np.ndarray:
  """Samples where the driver took over, without the last one if that was just to park"""
  taken = np.flatnonzero((mode[1:] == Mode.YOU) & (mode[:-1] != Mode.YOU)) + 1
  if len(taken) and not (mode[taken[-1]:] != Mode.YOU).any() and s[-1] - s[taken[-1] - 1] < PARKING_DISTANCE:
    taken = taken[:-1]
  return taken


def build_route(s: np.ndarray, fix_s: np.ndarray, lat: np.ndarray, lon: np.ndarray) -> tuple[np.ndarray, int] | None:
  """The route in meters for each sample from the first fix on, or None when GPS missed too much of the drive"""
  if len(fix_s) < ROUTE_MIN_FIXES or s[-1] <= 0:
    return None
  fix_s, first = np.unique(fix_s, return_index=True)  # standing still: one fix is enough
  holes = np.diff(fix_s, prepend=0.0, append=s[-1])
  if (fix_s[-1] - fix_s[0]) / s[-1] < ROUTE_MIN_COVERAGE or holes.max() / s[-1] > ROUTE_MAX_HOLE:
    return None
  lat, lon = lat[first], np.unwrap(lon[first], period=360.0)
  north = np.radians(lat - lat[0]) * 6371000.0
  east = np.radians(lon - lon[0]) * 6371000.0 * math.cos(math.radians(lat[0]))
  if max(np.ptp(north), np.ptp(east)) < ROUTE_MIN_SIZE:
    return None
  start = int(np.searchsorted(s, fix_s[0]))
  return np.column_stack((np.interp(s[start:], fix_s, east), np.interp(s[start:], fix_s, north))), start


def written_at(path: str = DRIVES_FILE) -> int | None:
  try:
    return os.stat(path).st_mtime_ns
  except OSError:
    return None


def read_efficiency(before: int | None, distance: float, path: str = DRIVES_FILE) -> float | None:
  """mi/kWh of this drive as measured by the Rivian connection, None without one. The file's drive in progress is only
  this one if the file changed since the start (before is when it was written then). It's up to a minute old."""
  try:
    if written_at(path) in (None, before):
      return None
    with open(path) as f:
      current = json.load(f)["current"]
    km, kwh = float(current["km"]), float(current["kwh"])
  except (OSError, ValueError, KeyError, TypeError):
    return None
  if km < EFFICIENCY_MIN_KM or kwh <= 0 or not 0.5 < km * 1000 / max(distance, 1.0) < 1.5:
    return None
  efficiency = km * CV.KPH_TO_MPH / kwh
  return efficiency if EFFICIENCY_RANGE[0] <= efficiency <= EFFICIENCY_RANGE[1] else None


class DriveRecorder:
  """A drive ends when the driver shifts to Park. The Rivian has no ignition to turn off: it stays on until about 5 s
  after a door opens, when the driver is already getting out. Turning off only ends a drive that didn't end in Park.
  Driving on afterwards without the truck turning off continues the same drive."""
  def __init__(self):
    self._recording = False
    self.parked = False
    self._finished: Drive | None = None
    self._reset()

  def _reset(self) -> None:
    self._efficiency_before = written_at()
    self._car_time: int | None = None
    self._v_ego = 0.0
    self._t = 0.0
    self._s = 0.0
    self._sampled_at = 0.0
    self._mode_time = [0.0] * len(Mode)
    self._samples: list[tuple[float, float, int]] = [(0.0, 0.0, Mode.YOU)]
    self._fixes: list[tuple[float, float, float]] = []
    self._fix_time = 0
    self._rejected = 0
    self.key = uuid.uuid4().hex  # of this drive
    self._park_time = 0.0
    self._ended_at = 0.0  # m, where the drive last ended
    self.parked = False

  def update(self, started: bool, sm) -> None:
    """Every UI frame, also while the screen is off"""
    if started:
      if not self._recording:
        self._recording = True
        self._finished = None
        self._reset()
      if sm.updated["carState"]:
        self._on_car(sm)
        if self._park_time >= PARK_TIME:
          self._end("park")
    elif self._recording:
      self._recording = False
      self._end("off")

  def _end(self, how: str) -> None:
    if self._s - self._ended_at < MOVED_AGAIN:
      return
    self._ended_at = self._s
    try:
      self._finished = self._finish(how)
    except Exception:  # never at the cost of the UI
      cloudlog.exception("post_drive.finish_failed")
      self._finished = None

  @property
  def position(self) -> tuple[float, float] | None:
    """where GPS last had the truck on this drive"""
    return self._fixes[-1][1:] if self._fixes else None

  def take(self) -> Drive | None:
    """The drive that just ended, once. None when the truck didn't go anywhere."""
    drive, self._finished = self._finished, None
    return drive

  def _on_car(self, sm) -> None:
    now = sm.logMonoTime["carState"]
    self.parked = sm["carState"].gearShifter == GearShifter.park
    if not self.parked:
      self._park_time = 0.0
      self._finished = None  # driving on before it was shown
    if self._car_time is not None and now > self._car_time:
      dt = min((now - self._car_time) * 1e-9, MAX_GAP)
      self._t += dt
      if self.parked and self._v_ego == 0:
        self._park_time += dt
      self._s += self._v_ego * dt
      self._mode_time[drive_mode(sm["selfdriveState"], sm["selfdriveStateSP"].mads)] += dt
    self._car_time = now
    v_ego = sm["carState"].vEgo
    self._v_ego = v_ego if math.isfinite(v_ego) and v_ego > MOVING else 0.0

    if self._t - self._sampled_at >= SAMPLE_TIME:
      self._sampled_at = self._t
      self._samples.append((self._t, self._s, self._mode_time.index(max(self._mode_time))))
      self._mode_time = [0.0] * len(Mode)
      self._on_gps(sm)

  def _on_gps(self, sm) -> None:
    source = latest_gps_source(sm)
    if source is None or sm.logMonoTime[source] == self._fix_time:
      return
    self._fix_time = sm.logMonoTime[source]
    gps = sm[source]
    lat, lon = gps.latitude, gps.longitude
    if not (0 <= gps.horizontalAccuracy <= GPS_MAX_ERROR and abs(lat) <= 90 and abs(lon) <= 180 and (lat, lon) != (0.0, 0.0)):
      return
    if self._fixes:
      last_s, last_lat, last_lon = self._fixes[-1]
      away = math.hypot(math.radians(lat - last_lat), math.radians((lon - last_lon + 180) % 360 - 180) * math.cos(math.radians(lat))) * 6371000.0
      if away > (self._s - last_s) * 1.2 + GPS_JUMP:
        self._rejected += 1
        if self._rejected < GPS_MAX_REJECTED:
          return
        self._fixes.clear()
    self._rejected = 0
    self._fixes.append((self._s, lat, lon))

  def _finish(self, how: str) -> Drive | None:
    samples = list(self._samples)  # the drive may go on
    if self._t > self._sampled_at:
      samples.append((self._t, self._s, self._mode_time.index(max(self._mode_time))))
    if self._s < MIN_DISTANCE:
      return None

    # leave out sitting in the truck before setting off and after parking
    data = np.array(samples)
    moved = np.flatnonzero(np.diff(data[:, 1]) > 0)
    data = data[moved[0]:moved[-1] + 2]
    t, s, mode = data[:, 0] - data[0, 0], data[:, 1], data[:, 2].astype(int)
    mode[0] = mode[1]

    fixes = np.array(self._fixes).reshape(-1, 3)
    route = build_route(s, *fixes.T)
    drive = Drive(t, s, mode, *(route or (None, 0)), mi_per_kwh=read_efficiency(self._efficiency_before, self._s))
    # how it went, never where
    cloudlog.event("post_drive.finished", how=how, km=round(drive.distance / 1000, 2), minutes=round(drive.duration / 60, 1), route=route is not None,
                   fixes=len(fixes), takeovers=len(drive.takeovers), efficiency=drive.mi_per_kwh is not None)
    return drive
