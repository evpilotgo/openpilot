"""
EVPilot: when a signalled low-speed turn sends the model a turn desire, for DesireHelper.

The model only sees a turn desire on its rising edge, and forgets it ~6.5 s later, so a turn signalled early (approaching,
waiting at a light, lining up) is dropped before the truck gets there. Re-send it until the truck has actually turned: wheel
near centre, and the heading hasn't changed STARTED_HEADING toward the signal yet. A pulse once the truck has turned reads
as a request for another turn.
Lining up before a turn moves the wheel 75-80 deg but the heading only ~5-15 deg. Early in a turn the heading lags the wheel
(the pulses that caused phantom turns on route 0000009c fired at 14-29 deg heading but 166-237 deg wheel), so the wheel limit
is what keeps pulses out of a turn; the heading latch covers the wheel coming back to centre after the turn with the blinker
still on.

After a completed turn (started latch tripped, then the blinker went off), a blinker that comes back on for the same side
within TURN_COOLDOWN gets no turn desire: route 2e5e/00000057 488.5 s, blinker back on 1.5 s after a right turn sent the truck
toward the next side street at 18 mph. Lane changes are unaffected.
It does get one once the truck has slowed down for another turn, wheel near centre: on c17ea97dc5472650/00000076 49.3 s a left
signalled at 2 mph, 4.7 s after a left, was ignored and the model turned right.
"""
import math

from openpilot.cereal import custom
from openpilot.common.constants import CV
from openpilot.common.realtime import DT_MDL

TurnDirection = custom.ModelDataV2SP.TurnDirection

WHEEL_CENTRED = 30.                       # deg, the wheel is near centre below this
REPULSE_INTERVAL = 60                     # model frames (3 s), keeps the pulse well under the ~6.5 s forget time
STARTED_HEADING = math.radians(30.)       # rad, latched until the turn desire ends
STARTED_ANGLE = 150.                      # deg, a wheel this far is a real turn (lining up reaches ~80), also latched
HEADING_STEER_RATIO = 15.2                # kinematic heading estimate (R1), a rough latch only
HEADING_WHEELBASE = 3.45                  # m
TURN_COOLDOWN = 5.                        # s
COOLDOWN_MIN = 2.                         # s, no second turn desire this soon, also when slow
COOLDOWN_SLOW_SPEED = 10 * CV.MPH_TO_MS


class TurnDesire:
  def __init__(self):
    self.frames = 0  # since the desire came on, or since its last pulse
    self.started = False
    self.heading = 0.  # rad turned toward the signalled side since the turn desire came on
    self.cooldown = 0.  # s left in which a new blinker gets no turn desire
    self.suppressed = False  # this blinker episode came on during the cooldown
    self.last_direction = TurnDirection.none  # side of the last turn that started
    self._prev_signalled = False

  def filter(self, direction, v_ego: float, steering_angle: float):
    """The signalled turn direction, or none while it's ignored after a turn. Once per model frame, before update"""
    self.cooldown = max(0., self.cooldown - DT_MDL)
    signalled = direction != TurnDirection.none
    if not signalled:
      self.suppressed = False
    elif not self._prev_signalled and self.cooldown > 0. and direction == self.last_direction:
      self.suppressed = True
    self._prev_signalled = signalled

    slowed_for_turn = v_ego < COOLDOWN_SLOW_SPEED and abs(steering_angle) < WHEEL_CENTRED
    if slowed_for_turn and self.cooldown <= TURN_COOLDOWN - COOLDOWN_MIN:
      self.suppressed = False
    return TurnDirection.none if self.suppressed else direction

  def update(self, direction, v_ego: float, steering_angle: float, max_interval: int) -> bool:
    """Whether to send the turn desire on this frame. False for one frame makes the next one a fresh rising edge"""
    if direction == TurnDirection.none:
      if self.started:
        self.cooldown = TURN_COOLDOWN
      self.frames, self.started, self.heading = 0, False, 0.
      return False

    self.frames += 1
    sign = 1. if direction == TurnDirection.turnLeft else -1.  # steering angle + = left
    yaw_rate = v_ego * math.tan(math.radians(steering_angle) / HEADING_STEER_RATIO) / HEADING_WHEELBASE
    self.heading += sign * yaw_rate * DT_MDL
    if self.heading > STARTED_HEADING or abs(steering_angle) > STARTED_ANGLE:
      self.started = True
      self.last_direction = direction

    if self.frames >= min(max_interval, REPULSE_INTERVAL) and not self.started and abs(steering_angle) < WHEEL_CENTRED:
      self.frames = 0
      return False
    return True
