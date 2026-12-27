"""
EVPilot: Speed Limit Follow (Rivian, openpilot longitudinal).

When the speed limit changes (the resolver's limit plus offset, so the Speed Limit Policy decides the sources), chime and
offer it as the new set speed:
- A drop of less than FOLLOW_BIG_DROP of the set speed applies on its own after FOLLOW_DROP_WINDOW.
- A bigger drop, and every raise, needs the driver's OK within FOLLOW_CONFIRM_WINDOW, else the set speed stays. The camera
  reads school zone signs as plain limits, also when they aren't in effect: on c17ea97dc5472650/0000004b it read 20 on a
  40 mph road three times.
- A click toward the new limit (+ for a raise, - for a drop) takes it right away, a click the other way keeps the driver's
  set speed. Either way that limit is left alone until a different one comes along.
- A limit within FOLLOW_MIN_CHANGE of the set speed is ignored, without a chime.
A lower map limit ahead is handed on by the resolver early enough to reach it where it begins.

sunnypilot's Speed Limit Assist asks the driver to confirm with cruise + / - button events, which the Rivian port doesn't
have (openpilot keeps the Rivian set speed itself, in CarStateExt), so on the Rivian Speed Limit Mode "Assist" runs this
instead.
"""
from openpilot.cereal import custom
from openpilot.common.constants import CV
from openpilot.common.realtime import DT_MDL
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import FOLLOW_BIG_DROP, FOLLOW_CONFIRM_WINDOW, \
  FOLLOW_DROP_WINDOW, FOLLOW_MIN_CHANGE
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP

FollowState = custom.LongitudinalPlanSP.SpeedLimit.FollowState
EventNameSP = custom.OnroadEventSP.EventName


class SpeedLimitFollow:
  def __init__(self):
    self.state = FollowState.off
    self.target = 0.      # m/s, pending or last applied set speed
    self.keep = 0.        # m/s, the set speed when the change came up
    self.counter = 0      # +1 per applied change, the car port acts on a new value
    self.timer = 0.
    self.handled = 0      # cluster-unit limit last applied or denied: not offered again until the limit changes
    self.confirm = False  # the pending change needs a click toward it (else it's ignored)

  def update(self, enabled: bool, long_enabled: bool, v_cruise: float, speed_limit: float, is_metric: bool,
             events_sp: EventsSP) -> None:
    """v_cruise: the current set speed, m/s. speed_limit: the limit plus offset, m/s, 0 for none."""
    if not enabled:
      self.state = FollowState.off
      self.timer = 0.
      return
    if self.state == FollowState.off:
      self.state = FollowState.idle

    conv = CV.MS_TO_KPH if is_metric else CV.MS_TO_MPH
    target = round(speed_limit * conv)
    current = round(v_cruise * conv)

    if not long_enabled or target <= 0:
      self.state = FollowState.idle
      self.timer = 0.
      return

    if self.state == FollowState.pending:
      keep = round(self.keep * conv)
      if current != keep:
        self.handled = round(self.target * conv)
        self.state = FollowState.idle
        if (current > keep) == (self.target > self.keep):
          self.counter += 1  # a click toward the new limit: take it now
        # otherwise a click away from it: keep the driver's set speed, and leave this limit alone
      elif target != round(self.target * conv):
        self._offer(target, current, conv, v_cruise, is_metric, events_sp)  # a different limit during the window
      else:
        self.timer = max(0., self.timer - DT_MDL)
        events_sp.add(EventNameSP.speedLimitFollowPending)
        if self.timer <= 0.:
          if not self.confirm:
            self.counter += 1  # a change that needed a click and got none is ignored
          self.handled = target
          self.state = FollowState.idle
      return

    if target != self.handled:
      self._offer(target, current, conv, v_cruise, is_metric, events_sp)

  def _offer(self, target: int, current: int, conv: float, v_cruise: float, is_metric: bool, events_sp: EventsSP) -> None:
    if abs(target - current) <= FOLLOW_MIN_CHANGE[is_metric]:
      self.handled = target
      self.state = FollowState.idle
      return
    self.state = FollowState.pending
    self.target = target / conv
    self.keep = v_cruise
    self.confirm = target > current or current - target >= FOLLOW_BIG_DROP * current
    self.timer = FOLLOW_CONFIRM_WINDOW if self.confirm else FOLLOW_DROP_WINDOW
    events_sp.add(EventNameSP.speedLimitFollowPending)
