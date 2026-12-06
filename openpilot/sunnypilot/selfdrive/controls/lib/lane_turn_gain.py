"""
Tighten the model's path in signalled low-speed turns.

Follow the plan (first): the model's steering request (action) lags its own planned path in turns. On
route c17ea97dc5472650/0000009e, just before the driver took over a failed right turn, the action was
0.003-0.025 1/m while the plan 1 s ahead was 0.036-0.076 and its tightest point within 3 s 0.093-0.141
(driver 0.110-0.163). While a lane turn desire is active, steer to the plan's curvature TURN_PLAN_LEAD
ahead when it bends further toward the signalled side than the action.

Gain (second, user setting, default 1.0 = off):

In tight turns from a stop the model's path is often too wide: on route c17ea97dc5472650/0000009c
the driver steered 1.3-1.9x the model's curvature in about 20 of 27 signalled turns. While a lane turn
desire is active, scale the part of the model's curvature that bends toward the signalled side.

- Only the signalled direction, and only the part above TURN_GAIN_MIN_CURVATURE, so lane keeping and
  the slight pre-steer before a turn are left alone.
- Full gain at low speed, none by TURN_GAIN_SPEED_BP[-1].
- Blended in and out over ~0.5 s, so the blinker cancelling mid-unwind doesn't step the command.
- The gain never pushes past the max curvature: turns the model already makes tight are left to it.
- Right turns get more: they go into the near lane and need a tighter radius than a left turn across to the
  far lane. On route 0000009e, 6 of 12 right turns needed the driver with the 1.3 gain (one ended in the
  oncoming lane), against 1 of 9 left turns.
- clip_curvature and the car's steering limits still apply afterwards.

Curvature sign: positive = right (controls steer from -desired_curvature).
"""
import numpy as np

from openpilot.cereal import custom
from openpilot.common.realtime import DT_CTRL

TurnDirection = custom.ModelDataV2SP.TurnDirection

TURN_GAIN = 1.0                    # left turns, default for LaneTurnGainLeft (off)
TURN_GAIN_RIGHT = 1.0              # default for LaneTurnGainRight (off)
TURN_GAIN_RANGE = (1.0, 1.8)       # user setting is clamped to this; 1.0 = off
TURN_GAIN_MIN_CURVATURE = 0.02     # 1/m (50 m radius)
TURN_GAIN_MAX_CURVATURE = 0.14     # 1/m (~7 m radius), the gain never pushes past this (the model alone still can)
TURN_GAIN_MAX_CURVATURE_RIGHT = 0.16  # 1/m (~6.3 m radius)
TURN_GAIN_SPEED_BP = [4.5, 8.0]    # m/s, full gain up to ~10 mph, none from ~18 mph
TURN_GAIN_SPEED_V = [1.0, 0.0]
TURN_GAIN_BLEND_RATE = 2.0         # blend units per second (0 -> 1 in 0.5 s)

TURN_PLAN_LEAD = 0.7               # s ahead on the model's planned path
TURN_PLAN_MIN_CURVATURE = 0.02     # 1/m, a plan bending less than this is lane keeping, left alone
TURN_PLAN_MAX_CURVATURE = 0.18     # 1/m (~5.5 m radius), following the plan never pushes past this
TURN_PLAN_SPEED_BP = [5.4, 8.0]    # m/s, full up to ~12 mph, none from ~18 mph
TURN_PLAN_SPEED_V = [1.0, 0.0]


def plan_curvature(t, yaw_rate, vel_x, lead: float = TURN_PLAN_LEAD) -> float | None:
  """Curvature of the model's planned path `lead` seconds ahead (orientationRate.z / velocity.x, same sign
  as action.desiredCurvature). None if the plan is unusable."""
  if len(t) < 2 or len(yaw_rate) != len(t) or len(vel_x) != len(t):
    return None
  k = float(np.interp(lead, t, yaw_rate)) / max(float(np.interp(lead, t, vel_x)), 1.0)
  return k if np.isfinite(k) else None



def turn_sign(turn_direction) -> float:
  # compare with ==: a capnp enum read from a message doesn't hash like the int, so a dict lookup always misses
  if turn_direction == TurnDirection.turnLeft:
    return -1.0
  if turn_direction == TurnDirection.turnRight:
    return 1.0
  return 0.0


class LaneTurnGain:
  def __init__(self):
    self.gain_left = TURN_GAIN
    self.gain_right = TURN_GAIN_RIGHT
    self.blend = 0.0
    self.direction = 0.0  # sign of the turn being blended, held while blending out

  def set_gains(self, left: float, right: float) -> None:
    lo, hi = TURN_GAIN_RANGE
    self.gain_left = float(np.clip(left, lo, hi)) if np.isfinite(left) else TURN_GAIN
    self.gain_right = float(np.clip(right, lo, hi)) if np.isfinite(right) else TURN_GAIN_RIGHT

  def reset(self):
    self.blend = 0.0
    self.direction = 0.0

  def update(self, curvature: float, v_ego: float, turn_direction, active: bool, plan_k: float | None = None) -> float:
    sign = turn_sign(turn_direction) if active else 0.0
    if sign != 0.0 and sign != self.direction:
      # a new turn (or the other direction): start the blend from 0 for it
      self.direction = sign
      self.blend = 0.0
    target = 1.0 if sign != 0.0 else 0.0
    step = TURN_GAIN_BLEND_RATE * DT_CTRL
    self.blend = float(np.clip(target, self.blend - step, self.blend + step))
    if self.blend <= 0.0:
      self.direction = 0.0
      return curvature

    # follow the plan: move toward the plan's curvature when it bends further into the turn than the action
    follow = self.blend * float(np.interp(v_ego, TURN_PLAN_SPEED_BP, TURN_PLAN_SPEED_V))
    if plan_k is not None and follow > 0.0:
      s, p = self.direction * curvature, self.direction * plan_k
      if p > TURN_PLAN_MIN_CURVATURE and p > s:
        target = min(p, max(s, TURN_PLAN_MAX_CURVATURE))
        curvature = self.direction * (s + follow * (target - s))

    right = self.direction > 0.0
    full_gain = self.gain_right if right else self.gain_left
    max_curvature = TURN_GAIN_MAX_CURVATURE_RIGHT if right else TURN_GAIN_MAX_CURVATURE
    gain = 1.0 + (full_gain - 1.0) * self.blend * float(np.interp(v_ego, TURN_GAIN_SPEED_BP, TURN_GAIN_SPEED_V))
    excess = self.direction * curvature - TURN_GAIN_MIN_CURVATURE
    if excess <= 0.0:
      return curvature
    tightened = self.direction * curvature + (gain - 1.0) * excess
    tightened = min(tightened, max(self.direction * curvature, max_curvature))
    return self.direction * tightened
