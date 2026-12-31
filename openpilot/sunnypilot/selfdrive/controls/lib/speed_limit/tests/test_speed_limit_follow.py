from openpilot.cereal import custom
from openpilot.common.constants import CV
from openpilot.common.realtime import DT_MDL
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit import FOLLOW_CONFIRM_WINDOW as ASK, FOLLOW_DROP_WINDOW as DROP
from openpilot.sunnypilot.selfdrive.controls.lib.speed_limit.speed_limit_follow import SpeedLimitFollow
from openpilot.sunnypilot.selfdrive.selfdrived.events import EventsSP

FollowState = custom.LongitudinalPlanSP.SpeedLimit.FollowState
PENDING = custom.OnroadEventSP.EventName.speedLimitFollowPending
MPH = CV.MPH_TO_MS


class Sim:
  def __init__(self, set_mph=55):
    self.f = SpeedLimitFollow()
    self.set_speed = set_mph * MPH
    self.applied = 0
    self.chimes = 0

  def step(self, limit_mph, seconds=DT_MDL, long_enabled=True, enabled=True):
    for _ in range(max(1, round(seconds / DT_MDL))):
      ev = EventsSP()
      was_pending = self.f.state == FollowState.pending
      self.f.update(enabled, long_enabled, self.set_speed, limit_mph * MPH, False, ev)
      if ev.has(PENDING) and not was_pending:
        self.chimes += 1
      if self.f.counter != self.applied:  # what the car port does
        self.applied = self.f.counter
        self.set_speed = self.f.target
    return self

  def click(self, mph, limit_mph):
    self.set_speed += mph * MPH
    return self.step(limit_mph)

  @property
  def set_mph(self):
    return round(self.set_speed / MPH)


def test_change_applies_after_the_window():
  s = Sim(55).step(45)
  assert s.f.state == FollowState.pending and s.chimes == 1 and s.set_mph == 55
  s.step(45, DROP - 0.5)
  assert s.set_mph == 55
  s.step(45, 1.0)
  assert s.set_mph == 45 and s.f.state == FollowState.idle and s.chimes == 1
  s.step(45, 10)  # nothing more for the same limit
  assert s.set_mph == 45 and s.chimes == 1


def test_new_limit_during_window_restarts():
  s = Sim(55).step(45, 2).step(35, 2)
  assert s.set_mph == 55 and s.f.state == FollowState.pending
  s.step(35, DROP)
  assert s.set_mph == 35


def test_already_at_the_limit_is_quiet():
  s = Sim(45).step(45, 10)
  assert s.chimes == 0 and s.set_mph == 45


def test_not_engaged_or_off_does_nothing():
  s = Sim(55).step(45, 10, long_enabled=False)
  assert s.chimes == 0 and s.set_mph == 55
  s = Sim(55).step(45, 10, enabled=False)
  assert s.chimes == 0 and s.set_mph == 55 and s.f.state == FollowState.off


def test_disengage_during_window_cancels_then_offers_again():
  s = Sim(55).step(45, 1).step(45, 1, long_enabled=False)
  assert s.set_mph == 55 and s.f.state == FollowState.idle
  s.step(45, DROP + 0.2)
  assert s.set_mph == 45 and s.chimes == 2


def test_no_limit():
  s = Sim(55).step(0, 10)
  assert s.chimes == 0 and s.set_mph == 55


def test_quiet_mode_plays_the_raise_chime():
  from openpilot.cereal import custom
  from openpilot.sunnypilot.selfdrive.ui.quiet_mode import ALERTS_ALWAYS_PLAY
  sp = custom.SelfdriveStateSP.AudibleAlert
  assert sp.promptSpeedLimitRaise in ALERTS_ALWAYS_PLAY and sp.promptSingleHigh not in ALERTS_ALWAYS_PLAY


def test_every_raise_needs_a_plus_click():
  for start, limit in ((35, 45), (45, 55), (55, 65)):  # in town, out of town, on the highway
    s = Sim(start).step(limit, ASK + 5)
    assert s.set_mph == start and s.f.state == FollowState.idle and s.chimes == 1
    s.step(limit, 10)  # not asked again for the same limit
    assert s.set_mph == start and s.chimes == 1
    s = Sim(start).step(limit, 1)
    assert s.f.confirm and s.click(1, limit).set_mph == limit and s.f.state == FollowState.idle


def test_big_drop_needs_a_minus_click():
  for start, limit in ((44, 22), (45, 22), (65, 35), (75, 45), (50, 30)):
    s = Sim(start).step(limit, ASK + 5)
    assert s.set_mph == start and s.f.state == FollowState.idle and s.chimes == 1
    s = Sim(start).step(limit, 1)
    assert s.f.confirm and s.click(-1, limit).set_mph == limit and s.f.state == FollowState.idle


def test_ordinary_drop_applies_on_its_own():
  for start, limit in ((65, 45), (55, 35), (44, 28), (40, 25), (75, 65)):
    s = Sim(start).step(limit)
    assert not s.f.confirm
    assert s.step(limit, DROP + 0.2).set_mph == limit


def test_click_direction_means_the_same_everywhere():
  # toward the new limit takes it at once, away from it keeps the driver's
  assert Sim(55).step(45, 1).click(-1, 45).set_mph == 45
  assert Sim(55).step(45, 1).click(1, 45).step(45, 10).set_mph == 56
  assert Sim(44).step(22, 1).click(1, 22).step(22, 10).set_mph == 45
  assert Sim(35).step(45, 1).click(-1, 45).step(45, 10).set_mph == 34


def test_kept_limit_is_left_alone_until_a_different_one():
  s = Sim(55).step(45, 1).click(1, 45).step(45, 10)
  assert s.set_mph == 56 and s.chimes == 1
  assert s.step(40, DROP + 0.2).set_mph == 40 and s.chimes == 2


def test_tiny_changes_are_ignored():
  for limit in (43, 44, 46, 47):
    s = Sim(45).step(limit, 10)
    assert s.set_mph == 45 and s.chimes == 0
  assert Sim(45).step(42).chimes == 1 and Sim(45).step(48).chimes == 1


def test_window_ends_quietly_when_the_limit_returns_near_the_set_speed():
  s = Sim(45).step(22, 1).step(44, 10)
  assert s.set_mph == 45 and s.chimes == 1 and s.f.state == FollowState.idle


def test_big_drop_replaced_by_an_ordinary_one():
  s = Sim(55).step(25, 1).step(45, DROP + 0.2)
  assert s.set_mph == 45


def test_metric():
  def run(start, limit, t):
    f, v, k = SpeedLimitFollow(), start / 3.6, 0
    for _ in range(round(t / DT_MDL)):
      f.update(True, True, v, limit / 3.6, True, EventsSP())
      if f.counter != k:
        k, v = f.counter, f.target
    return round(v * 3.6)
  assert run(100, 80, DROP + 0.2) == 80
  assert run(70, 30, ASK + 5) == 70   # big drop: asks
  assert run(100, 97, 10) == 100      # within 3 km/h
  assert run(80, 100, ASK + 5) == 80  # raise: asks


def test_alert_text():
  from types import SimpleNamespace as NS
  from openpilot.sunnypilot.selfdrive.selfdrived.events import speed_limit_follow_alert
  sp = custom.SelfdriveStateSP.AudibleAlert

  def alert(keep, target, confirm):
    sl = NS(follow=NS(target=target * MPH, keep=keep * MPH, confirm=confirm), resolver=NS(distToSpeedLimit=0.))
    a = speed_limit_follow_alert(None, None, {'longitudinalPlanSP': NS(speedLimit=sl)}, False, 0, None)
    return a.alert_text_1, a.alert_text_2, a.audible_alert
  assert alert(44, 22, True) == ("Speed limit 22 mph: click - to set", "Otherwise staying at 44 mph", sp.promptSpeedLimitRaise)
  assert alert(35, 45, True) == ("Speed limit 45 mph: click + to set", "Otherwise staying at 35 mph", sp.promptSpeedLimitRaise)
  assert alert(55, 45, False) == ("Set speed changing to 45 mph", "Click + to keep 55 mph", sp.promptSingleHigh)
