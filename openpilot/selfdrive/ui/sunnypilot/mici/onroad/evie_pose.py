"""Evie Mode: what the eyes should be doing. No drawing here, so it can be tested without a screen.

What wins when several things happen: hard braking, then a blind spot car or a blinker, then steering, then mood.
Alerts are above all of these and are handled by the renderer. Left on the screen is left on the road.
"""
import math
from dataclasses import dataclass, replace

HARD_BRAKE = -3.5         # m/s^2, below the regen of ordinary one-pedal driving
HARD_BRAKE_END = -2.0
HARD_BRAKE_HOLD = 1.2     # s
SLOWING = -0.7            # m/s^2, the eyes start to dip here
SLOWING_FULL = -2.5
STOPPED_TIME = 1.5        # s stopped before the eyes relax
LEAD_MOVES = 0.8          # m/s
LEAD_MOVES_TIME = 0.3     # s
LEAD_MAX_DISTANCE = 15.   # m
GO_TIME = 2.0             # s
HAPPY_TIME = 1.4          # s after engaging
GLANCE_TIME = 1.2         # s at a car that shows up in the blind spot. it can stay there for minutes
YAW_SCALE = 0.25          # rad of heading change ahead for most of the gaze
WHEEL_SCALE = 150.        # deg of steering wheel, only at parking speeds
WHEEL_MAX_SPEED = 6.      # m/s
UNSURE_START = 0.5        # confidence, same zones as the confidence ball
UNSURE_FULL = 0.2
GUARD_MIN = 0.05          # Lane Guard push, fraction of full scale

ENGAGED, OFF, WARN = 'engaged', 'off', 'warn'
BLIND_SPOT, SIGNAL, GUARD = 'blind_spot', 'signal', 'guard'


@dataclass(frozen=True)
class Signals:
  engaged: bool = False           # steering is on
  v_ego: float = 0.
  a_ego: float = 0.
  standstill: bool = False
  yaw_ahead: float = 0.           # rad, planned heading change over the next 2.5 s, positive right
  steering_angle: float = 0.      # deg, positive left
  left_blinker: bool = False
  right_blinker: bool = False
  left_blind_spot: bool = False
  right_blind_spot: bool = False
  lead_distance: float | None = None
  lead_speed: float = 0.
  confidence: float = 1.
  guard_push: float = 0.          # -1..1, positive pushes right, away from the left


@dataclass(frozen=True)
class Pose:
  gaze_x: float = 0.   # -1 left .. 1 right
  gaze_y: float = 0.   # -1 up .. 1 down
  roll: float = 0.     # deg, clockwise
  open: float = 1.
  lid: float = 0.      # fraction of the eye under the upper lid
  tilt: float = 0.     # brow: positive stern, negative worried
  smile: float = 0.    # fraction of the eye under a raised lower lid
  size: float = 1.
  pupil: float = 1.
  color: str = OFF
  edge: tuple[str, int] | None = None  # marker at a screen edge: kind, side (-1 left, 1 right)
  snap: bool = False   # no easing


POSE_FIELDS = ('gaze_x', 'gaze_y', 'roll', 'open', 'lid', 'tilt', 'smile', 'size', 'pupil')


def _ramp(x: float, start: float, full: float) -> float:
  return min(1., max(0., (x - start) / (full - start)))


class EvieMind:
  def __init__(self):
    self._engaged = False
    self._happy_until = 0.
    self._brake_until = 0.
    self._braking = False
    self._stopped_since: float | None = None
    self._lead_moves_since: float | None = None
    self._go_until = 0.
    self._go_done = False
    self._blind = {-1: False, 1: False}
    self._glance_until = {-1: 0., 1: 0.}

  def update(self, s: Signals, now: float) -> Pose:
    pose = self._drive(s, now)

    if self._hard_braking(s, now):
      return replace(pose, gaze_y=.22, open=1.24, lid=0., tilt=0., smile=0., size=1.1, pupil=.5, color=WARN, edge=self._edge(s), snap=True)

    side = self._look_to_side(s, now)
    if side:
      beside = s.left_blind_spot if side < 0 else s.right_blind_spot
      look = {'open': 1.06, 'tilt': .18, 'pupil': .8, 'lid': 0.} if beside else {'gaze_y': -.12, 'lid': .1}
      pose = replace(pose, gaze_x=float(side), smile=0., **look)
    return replace(pose, edge=self._edge(s))

  def _drive(self, s: Signals, now: float) -> Pose:
    if s.engaged and not self._engaged:
      self._happy_until = now + HAPPY_TIME
    self._engaged = s.engaged

    stopped = self._stopped(s, now)
    going = self._lead_leaves(s, now)

    gaze = math.tanh(s.yaw_ahead / YAW_SCALE)
    if s.v_ego < WHEEL_MAX_SPEED and not s.standstill:
      wheel = math.tanh(-s.steering_angle / WHEEL_SCALE)
      gaze = max(gaze, wheel, key=abs)
    if abs(s.guard_push) >= GUARD_MIN:
      gaze = max(-1., min(1., gaze + .4 * s.guard_push))
    if stopped:
      gaze = 0.

    unsure = 1. - _ramp(s.confidence, UNSURE_FULL, UNSURE_START) if s.engaged else 0.
    slowing = _ramp(s.a_ego, SLOWING, SLOWING_FULL)
    color = OFF if not s.engaged else WARN if unsure > .5 else ENGAGED

    if s.engaged and now < self._happy_until:
      return Pose(gaze_x=gaze, roll=6 * gaze, open=.94, smile=.62, color=color)
    if going:
      return Pose(gaze_y=-.42, open=1.14, pupil=1.15, smile=.14, color=color)
    if stopped:
      # slow glances around, a still look most of the time
      phase = math.sin(now * .9)
      return Pose(gaze_x=math.copysign(.45, phase) if abs(phase) > .75 else 0., lid=.36, smile=.1, color=color)
    lid = max(.24 * slowing, .2 * unsure, 0. if s.engaged else .3)
    return Pose(gaze_x=gaze, gaze_y=.5 * slowing, roll=6 * gaze, lid=lid, tilt=-.62 * unsure, pupil=1. + .1 * slowing - .14 * unsure,
                smile=.1 * (1. - slowing) * (1. - unsure) if s.engaged else 0., color=color)

  def _hard_braking(self, s: Signals, now: float) -> bool:
    if s.a_ego < HARD_BRAKE and s.v_ego > 1.:
      if not self._braking:
        self._brake_until = now + HARD_BRAKE_HOLD
      self._braking = True
    elif s.a_ego > HARD_BRAKE_END or s.standstill:
      self._braking = False
    return self._braking or now < self._brake_until

  def _look_to_side(self, s: Signals, now: float) -> int:
    for side, blind in ((-1, s.left_blind_spot), (1, s.right_blind_spot)):
      if blind and not self._blind[side]:
        self._glance_until[side] = now + GLANCE_TIME
      self._blind[side] = blind
    if s.left_blinker != s.right_blinker:  # not the hazards
      return -1 if s.left_blinker else 1
    glances = [side for side in (-1, 1) if self._blind[side] and now < self._glance_until[side]]
    return max(glances, key=lambda side: self._glance_until[side]) if glances else 0

  @staticmethod
  def _edge(s: Signals) -> tuple[str, int] | None:
    blinker = (-1 if s.left_blinker else 1) if s.left_blinker != s.right_blinker else 0
    if (blinker < 0 and s.left_blind_spot) or (blinker > 0 and s.right_blind_spot):
      return BLIND_SPOT, blinker
    if blinker:
      return SIGNAL, blinker
    if s.left_blind_spot != s.right_blind_spot:
      return BLIND_SPOT, -1 if s.left_blind_spot else 1
    if abs(s.guard_push) >= GUARD_MIN:
      return GUARD, -1 if s.guard_push > 0 else 1
    return None

  def _stopped(self, s: Signals, now: float) -> bool:
    if not s.standstill:
      self._stopped_since = None
      return False
    if self._stopped_since is None:
      self._stopped_since = now
      self._go_done = False
    return now - self._stopped_since > STOPPED_TIME

  def _lead_leaves(self, s: Signals, now: float) -> bool:
    if not s.standstill:
      self._lead_moves_since = None
      self._go_until = 0.
      return False
    if s.lead_distance is not None and s.lead_distance < LEAD_MAX_DISTANCE and s.lead_speed > LEAD_MOVES:
      if self._lead_moves_since is None:
        self._lead_moves_since = now
      if not self._go_done and now - self._lead_moves_since >= LEAD_MOVES_TIME:
        self._go_done = True
        self._go_until = now + GO_TIME
    else:
      self._lead_moves_since = None
      if s.lead_distance is not None and s.lead_speed < .3 and now >= self._go_until:
        self._go_done = False  # stop and go: ready for the next time it leaves
    return now < self._go_until
