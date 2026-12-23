from openpilot.common.test import OpenpilotTestCase
from opendbc.car.structs import car
from openpilot.cereal import custom
from openpilot.common.realtime import DT_CTRL
from openpilot.selfdrive.controls.lib.longcontrol import LongControl, LongCtrlState, long_control_state_trans

ACCEL_LIMITS = (-3.5, 2.0)


class TestLongControlStateTransition(OpenpilotTestCase):

  def test_stay_stopped(self):
    CP_SP = custom.CarParamsSP.new_message()
    active = True
    current_state = LongCtrlState.stopping
    next_state = long_control_state_trans(CP_SP, active, current_state,
                             should_stop=True, brake_pressed=False, cruise_standstill=False)
    assert next_state == LongCtrlState.stopping
    next_state = long_control_state_trans(CP_SP, active, current_state,
                             should_stop=False, brake_pressed=True, cruise_standstill=False)
    assert next_state == LongCtrlState.stopping
    next_state = long_control_state_trans(CP_SP, active, current_state,
                             should_stop=False, brake_pressed=False, cruise_standstill=True)
    assert next_state == LongCtrlState.stopping
    next_state = long_control_state_trans(CP_SP, active, current_state,
                             should_stop=False, brake_pressed=False, cruise_standstill=False)
    assert next_state == LongCtrlState.pid
    active = False
    next_state = long_control_state_trans(CP_SP, active, current_state,
                             should_stop=False, brake_pressed=False, cruise_standstill=False)
    assert next_state == LongCtrlState.off

  def test_engage(self):
    CP_SP = custom.CarParamsSP.new_message()
    active = True
    current_state = LongCtrlState.off
    next_state = long_control_state_trans(CP_SP, active, current_state,
                             should_stop=True, brake_pressed=False, cruise_standstill=False)
    assert next_state == LongCtrlState.stopping
    next_state = long_control_state_trans(CP_SP, active, current_state,
                             should_stop=False, brake_pressed=True, cruise_standstill=False)
    assert next_state == LongCtrlState.stopping
    next_state = long_control_state_trans(CP_SP, active, current_state,
                             should_stop=False, brake_pressed=False, cruise_standstill=True)
    assert next_state == LongCtrlState.stopping
    next_state = long_control_state_trans(CP_SP, active, current_state,
                             should_stop=False, brake_pressed=False, cruise_standstill=False)
    assert next_state == LongCtrlState.pid


class TestLongControlCrawlGuard(OpenpilotTestCase):
  """Route 86a69c7afc58c683/0000008f: after a long stop behind a lead, the integral (built while the truck
  braked harder than asked) held it at 0.375 m/s with accel +0.05 for a target of -0.13, above the 0.3 m/s
  stop threshold, until the driver braked 1.4 m behind the car."""

  @staticmethod
  def _make():
    CP = car.CarParams.new_message()
    CP.longitudinalTuning.kiBP = [0.]
    CP.longitudinalTuning.kiV = [0.2]
    CP.stopAccel = -0.2
    return LongControl(CP, custom.CarParamsSP.new_message())

  @staticmethod
  def _cs(v_ego, a_ego):
    CS = car.CarState.new_message()
    CS.vEgo = float(v_ego)
    CS.aEgo = float(a_ego)
    return CS

  def _brake_to_crawl(self, LoC):
    # 10 s of braking at -1.3 from 16 m/s with the truck decelerating 0.2 harder than the target
    v = 16.0
    for _ in range(int(10 / DT_CTRL)):
      LoC.update(True, self._cs(v, -1.5), -1.3, False, ACCEL_LIMITS)
      v = max(v - 1.5 * DT_CTRL, 1.2)
    return v

  def test_braking_builds_positive_integral(self):
    LoC = self._make()
    self._brake_to_crawl(LoC)
    assert LoC.pid.i > 0.15  # the windup this guard is for

  def test_crawl_never_throttles_while_plan_brakes(self):
    LoC = self._make()
    self._brake_to_crawl(LoC)
    for _ in range(int(2 / DT_CTRL)):
      out = LoC.update(True, self._cs(0.375, 0.0), -0.13, False, ACCEL_LIMITS)
      assert out <= -0.13 + 1e-6
      assert LoC.long_control_state == LongCtrlState.pid
    assert LoC.pid.i <= 0.

  def test_stops_after_crawl(self):
    # with the guard the car keeps slowing, so should_stop (v < 0.3) arrives and the stopping state takes over
    LoC = self._make()
    self._brake_to_crawl(LoC)
    v, out = 0.375, 0.
    for _ in range(int(3 / DT_CTRL)):
      out = LoC.update(True, self._cs(v, out), -0.13, v < 0.3 and -0.13 < 0.1, ACCEL_LIMITS)
      v = max(v + out * DT_CTRL, 0.)
    assert LoC.long_control_state == LongCtrlState.stopping
    assert out < 0.

  def test_unchanged_above_crawl_speed(self):
    LoC, ref = self._make(), self._make()
    self._brake_to_crawl(LoC)
    self._brake_to_crawl(ref)
    out = LoC.update(True, self._cs(5.0, 0.0), -0.13, False, ACCEL_LIMITS)
    assert LoC.pid.i > 0.15  # integral kept at speed
    assert out > -0.13

  def test_unchanged_when_plan_accelerates(self):
    LoC = self._make()
    self._brake_to_crawl(LoC)
    i_before = LoC.pid.i
    out = LoC.update(True, self._cs(0.375, 0.0), 0.3, False, ACCEL_LIMITS)
    assert out > 0.3  # pull-away keeps the integral
    assert LoC.pid.i >= i_before
