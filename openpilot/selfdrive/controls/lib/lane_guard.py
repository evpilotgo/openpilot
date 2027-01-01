import math
from dataclasses import dataclass, field
from functools import cached_property
from typing import NamedTuple

import numpy as np

from openpilot.cereal import log
from openpilot.common.realtime import DT_CTRL
from openpilot.selfdrive.controls.lib.ldw import CAMERA_OFFSET
from openpilot.selfdrive.modeld.constants import ModelConstants

LaneChangeState = log.LaneChangeState

# Adds a small curvature on top of the model's so the body stays inside the lane lines and never crosses a road edge.
# It stays at zero while the model's planned path keeps a margin from them.

MARGIN = 0.15  # m, gap to keep between the body and a road edge
LOOKAHEAD_T = (1.0, 1.5, 2.0)  # s, points of the plan that are checked, closer ones oscillate with the steering lag
MIN_LOOKAHEAD_DIST = 10.0  # m
MIN_SPEED = 8.0  # m/s
MIN_LINE_PROB, MIN_LINE_PROB_KEEP = 0.7, 0.6  # a line is trusted above the first, and stays trusted down to the second
MAX_LINE_STD = 0.3  # m
MAX_EDGE_STD = 1.0  # m
MAX_EDGE_T = 1.5  # s, the edge 2 s ahead often runs straight on past a junction the model turns into
MIN_LANE_WIDTH = 2.0  # m, narrower is a misdetection
MAX_LANE_WIDTH = 4.5  # m, wider is a missing center line, a merge, an exit or a shoulder: only the curb line is guarded
LANE_CHANGE_COOLDOWN = 1.0  # s, lines are unguarded this long after a lane change or the blinker
MIN_CURVE = 1 / 2000.  # 1/m, lines are guarded in curves, where the model cuts them
LANE_CURVE_T = 2.5  # s, how far ahead the lane curvature is measured


@dataclass(frozen=True)
class Tune:
  half_width: float = 1.921 / 2  # m, Model Y body without mirrors
  max_lat_accel: float = 1.0  # m/s^2
  max_lat_jerk: float = 4.0  # m/s^3
  target_tau: float = 0.0  # s, low-pass on the target, 0 is off
  line_margin: float = MARGIN  # m, gap to keep from a lane line
  # On straights the model leaves the lane on purpose, to pass parked cars or make room in a bike lane, so lines are only
  # guarded in curves. Above this speed those are rare and lines are guarded on straights too.
  straight_min_speed: float = math.inf


STOCK = Tune()
TUNES = {
  # R1T/R1S body is 2.014 m. Gentle and low-passed: on route 00000014 74 noticeable nudges became 21, p95 lateral jerk
  # 4 -> 0.5 m/s^3. The model holds the truck 10-35 cm right of center, so lines are guarded on straights above 35 mph.
  "rivian": Tune(half_width=2.014 / 2, max_lat_accel=0.4, max_lat_jerk=0.8, target_tau=0.5, line_margin=0.25, straight_min_speed=15.6),
}


LINE, EDGE = "line", "edge"


class Gap(NamedTuple):
  """From the body to something guarded, m, negative is over it"""
  gap: float
  margin: float
  kind: str  # LINE or EDGE

  @property
  def push(self) -> float:
    # closer than the margin pushes away, and the part over the line counts twice
    return max(self.margin - self.gap, 0.0) + max(-self.gap, 0.0)


def _strongest(gaps: list[Gap]) -> tuple[float, str | None]:
  """The strongest push on one side, and what it is away from"""
  push, kind = max(((g.push, g.kind) for g in gaps), key=lambda p: p[0], default=(0.0, None))
  return push, kind if push > 0.0 else None


@dataclass
class GuardInfo:
  # what lane guard is looking at, for the opview app. Gaps are body to the nearest guarded line or edge on that side over
  # the checked points (m, negative is over it), 0 when nothing is guarded on that side.
  left_line: bool = False
  right_line: bool = False
  left_edge: bool = False
  right_edge: bool = False
  left_gap: float = 0.0
  right_gap: float = 0.0
  source: str | None = None  # LINE or EDGE: what the push is away from

  @classmethod
  def of(cls, lefts: list[Gap], rights: list[Gap], source: str | None) -> "GuardInfo":
    return cls(left_line=any(g.kind == LINE for g in lefts), right_line=any(g.kind == LINE for g in rights),
               left_edge=any(g.kind == EDGE for g in lefts), right_edge=any(g.kind == EDGE for g in rights),
               left_gap=float(min((g.gap for g in lefts), default=0.0)), right_gap=float(min((g.gap for g in rights), default=0.0)),
               source=source)


Curve = tuple[np.ndarray, np.ndarray]  # x, y


@dataclass(frozen=True)
class RoadPoint:
  """Where everything is at one of LOOKAHEAD_T: x ahead along the path, the rest to the right. None when not there or trusted"""
  t: float
  x: float
  car: float
  lines: list[float]  # left, right of the lane the truck is in
  edges: list[float | None]  # left, right


class Road:
  """What lane guard reads from one modelV2. The model sends 20 a second and lane guard runs at 100 Hz, so each is worked
  out once, and only when it's needed."""
  def __init__(self, model_v2):
    self.model_v2 = model_v2
    self.has_lines = len(model_v2.laneLines) == 4 and len(model_v2.laneLineStds) == 4
    self.usable = self.has_lines and len(model_v2.position.x) == ModelConstants.IDX_N and \
                  len(model_v2.roadEdges) == 2 and len(model_v2.roadEdgeStds) == 2

  @cached_property
  def line_quality(self) -> list[tuple[float, float]]:
    """(prob, std) of the left and right line"""
    return [(self.model_v2.laneLineProbs[i], self.model_v2.laneLineStds[i]) for i in (1, 2)]

  @cached_property
  def lines(self) -> list[Curve]:
    return [_curve(self.model_v2.laneLines[i]) for i in (1, 2)]

  @cached_property
  def points(self) -> list[RoadPoint]:
    path_x, path_y = _curve(self.model_v2.position)
    edges = [_curve(e) if std < MAX_EDGE_STD else None for e, std in zip(self.model_v2.roadEdges, self.model_v2.roadEdgeStds, strict=True)]
    out = []
    for t in LOOKAHEAD_T:
      x = np.interp(t, ModelConstants.T_IDXS, path_x)
      out.append(RoadPoint(t, float(x), float(np.interp(t, ModelConstants.T_IDXS, path_y)) - CAMERA_OFFSET,
                           lines=[float(np.interp(x, *line)) for line in self.lines],
                           edges=[float(np.interp(x, *edge)) if edge is not None else None for edge in edges]))
    return out


def _curve(line) -> Curve:
  return np.array(line.x), np.array(line.y)


# the x^2 term of a least squares parabola through equally spaced points 1 apart is a fixed weighted sum of them
CURVE_POINTS = 10
_U = np.arange(CURVE_POINTS) - (CURVE_POINTS - 1) / 2
CURVE_WEIGHTS = (_U ** 2 - np.mean(_U ** 2)) / np.sum((_U ** 2 - np.mean(_U ** 2)) ** 2)


def get_lane_curvature(v_ego: float, lines: list[Curve]) -> float:
  # curvature of the mean of the lines, positive to the right like desiredCurvature
  xs, step = np.linspace(5.0, max(30.0, LANE_CURVE_T * v_ego), CURVE_POINTS, retstep=True)
  center = sum(np.interp(xs, x, y) for x, y in lines) / len(lines)
  return float(2 * CURVE_WEIGHTS @ center / step ** 2)


def get_lane_guard_curvature(v_ego: float, road: Road, line_valid: list[bool], left_hand_traffic: bool = False,
                             tune: Tune = STOCK) -> tuple[float, GuardInfo]:
  # Without the curb line (right, left in left-hand traffic) the other one is often only the imagined middle of the road,
  # so lines need the curb line.
  guard_lines = line_valid[0 if left_hand_traffic else 1] and \
    (v_ego > tune.straight_min_speed or
     abs(get_lane_curvature(v_ego, [line for line, valid in zip(road.lines, line_valid, strict=True) if valid])) > MIN_CURVE)

  curvature, source = 0.0, None
  all_lefts: list[Gap] = []
  all_rights: list[Gap] = []
  for p in road.points:
    body_left, body_right = p.car - tune.half_width, p.car + tune.half_width
    lefts, rights = [], []
    if p.t <= MAX_EDGE_T:
      left_edge, right_edge = p.edges
      if left_edge is not None:
        lefts.append(Gap(body_left - left_edge, MARGIN, EDGE))
      if right_edge is not None:
        rights.append(Gap(right_edge - body_right, MARGIN, EDGE))
    if guard_lines:
      left_line, right_line = p.lines
      both = all(line_valid)
      width = right_line - left_line
      if not both or width >= MIN_LANE_WIDTH:
        wide = both and width >= MAX_LANE_WIDTH  # the far line is often the other road edge
        if line_valid[0] and (left_hand_traffic or not wide):
          lefts.append(Gap(body_left - left_line, tune.line_margin, LINE))
        if line_valid[1] and (not left_hand_traffic or not wide):
          rights.append(Gap(right_line - body_right, tune.line_margin, LINE))

    # pure pursuit: the curvature that moves the path by the push at distance x
    (push_left, left_kind), (push_right, right_kind) = _strongest(lefts), _strongest(rights)
    point = 2 / max(p.x, MIN_LOOKAHEAD_DIST) ** 2 * (push_left - push_right)
    if abs(point) > abs(curvature):
      curvature, source = point, left_kind if point > 0.0 else right_kind
    all_lefts += lefts
    all_rights += rights

  max_curvature = tune.max_lat_accel / max(v_ego, MIN_SPEED) ** 2
  return float(np.clip(curvature, -max_curvature, max_curvature)), GuardInfo.of(all_lefts, all_rights, source)


CURVATURE_EPS = 1e-9  # 1/m, a 1000 km radius: below this lane guard is doing nothing

# why lane guard is not guarding right now, for the opview app (LaneGuardState.PausedReason in custom.capnp)
PAUSED_NONE, PAUSED_DRIVER, PAUSED_LANE_CHANGE, PAUSED_SLOW = "none", "driverSteering", "laneChange", "slow"


@dataclass
class LaneGuardStatus:
  # one controlsd frame of lane guard, published in carControlSP.laneGuard
  active: bool = False  # guarding: openpilot steering, the driver not, fast enough
  paused: str = PAUSED_NONE  # set while openpilot steers but lane guard does not, or guards only the road edges
  curvature: float = 0.0  # 1/m added to the model's, positive pushes right (away from the left)
  info: GuardInfo = field(default_factory=GuardInfo)


class LaneGuard:
  def __init__(self, tune=STOCK, dt=DT_CTRL):
    self.tune, self.dt = tune, dt
    self.target = self.curvature = self.lane_change_timer = 0.0
    self.line_valid = [False, False]  # left, right
    self.status = LaneGuardStatus()
    self._road: Road | None = None

  def _get_road(self, model_v2) -> Road:
    # SubMaster has a new reader for each message, so the same one is the same message
    if self._road is None or model_v2 is not self._road.model_v2:
      self._road = Road(model_v2)
    return self._road

  def update(self, v_ego, model_v2, active, blinker=False, left_hand_traffic=False, driver_steering=False):
    # active: openpilot is steering with lane guard on. driver_steering pauses it like active=False, but is reported as a pause.
    # a blinker means the driver is about to leave the lane, also below the lane change speed. Road edges stay guarded.
    steering = active
    active = active and not driver_steering
    lane_change = blinker or model_v2.meta.laneChangeState != LaneChangeState.off
    self.lane_change_timer = LANE_CHANGE_COOLDOWN if lane_change else max(self.lane_change_timer - self.dt, 0.0)

    road = self._get_road(model_v2)
    if self.lane_change_timer == 0.0 and road.has_lines:
      self.line_valid = [prob > (MIN_LINE_PROB_KEEP if valid else MIN_LINE_PROB) and std < MAX_LINE_STD
                         for valid, (prob, std) in zip(self.line_valid, road.line_quality, strict=True)]
    else:
      self.line_valid = [False, False]

    guarding = active and v_ego > MIN_SPEED
    if guarding and road.usable:
      target, info = get_lane_guard_curvature(v_ego, road, self.line_valid, left_hand_traffic, self.tune)
    else:
      target, info = 0.0, GuardInfo()

    if self.tune.target_tau > 0.0:
      self.target += (target - self.target) * min(self.dt / self.tune.target_tau, 1.0)
      # the low-pass only ever approaches zero; snap the tail so it can't decay into ~1e-300 values
      if abs(self.target) < CURVATURE_EPS:
        self.target = 0.0
      target = self.target
    max_change = self.tune.max_lat_jerk / max(v_ego, MIN_SPEED) ** 2 * self.dt
    self.curvature = float(np.clip(target, self.curvature - max_change, self.curvature + max_change))
    if abs(self.curvature) < CURVATURE_EPS:
      self.curvature = 0.0

    if not steering:
      paused = PAUSED_NONE  # openpilot is not steering: nothing to show
    elif driver_steering:
      paused = PAUSED_DRIVER
    elif v_ego <= MIN_SPEED:
      paused = PAUSED_SLOW
    elif self.lane_change_timer > 0.0:
      paused = PAUSED_LANE_CHANGE  # the lines are not guarded, the road edges still are
    else:
      paused = PAUSED_NONE
    if self.curvature == 0.0:
      info.source = None
    elif info.source is None:  # the push ramps out after the target drops: keep saying what it was away from until it is gone
      info.source = self.status.info.source
    self.status = LaneGuardStatus(active=guarding, paused=paused, curvature=self.curvature, info=info)
    return self.curvature


_SOURCES = {None: "none", LINE: "laneLine", EDGE: "roadEdge"}


def fill_lane_guard_state(out, enabled: bool, status: LaneGuardStatus) -> None:
  # out is a CarControlSP.LaneGuardState builder
  out.enabled = enabled
  out.active = status.active
  out.pausedReason = status.paused
  out.curvature = status.curvature
  out.source = _SOURCES[status.info.source]
  out.leftLineGuarded, out.rightLineGuarded = status.info.left_line, status.info.right_line
  out.leftEdgeGuarded, out.rightEdgeGuarded = status.info.left_edge, status.info.right_edge
  out.leftGap, out.rightGap = status.info.left_gap, status.info.right_gap
