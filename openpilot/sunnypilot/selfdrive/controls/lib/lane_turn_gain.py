"""
Tighten the model's path in signalled low-speed turns.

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

TURN_GAIN = 1.3                    # left turns, default for LaneTurnGainLeft
TURN_GAIN_RIGHT = 1.5              # default for LaneTurnGainRight
TURN_GAIN_RANGE = (1.0, 1.8)       # user setting is clamped to this; 1.0 = off
TURN_GAIN_MIN_CURVATURE = 0.02     # 1/m (50 m radius)
TURN_GAIN_MAX_CURVATURE = 0.14     # 1/m (~7 m radius), the gain never pushes past this (the model alone still can)
TURN_GAIN_MAX_CURVATURE_RIGHT = 0.16  # 1/m (~6.3 m radius)
TURN_GAIN_SPEED_BP = [4.5, 8.0]    # m/s, full gain up to ~10 mph, none from ~18 mph
TURN_GAIN_SPEED_V = [1.0, 0.0]
TURN_GAIN_BLEND_RATE = 2.0         # blend units per second (0 -> 1 in 0.5 s)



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

  def update(self, curvature: float, v_ego: float, turn_direction, active: bool) -> float:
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
