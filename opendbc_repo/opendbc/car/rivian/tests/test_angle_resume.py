from types import SimpleNamespace

from opendbc.car.rivian.ext_controller import ExternalController


def make_cs(angle, rate=0.0, pressed=False, torque=0.0, v=14.8, eac_status=1, eac_error_code=0):
  out = SimpleNamespace(steeringAngleDeg=angle, steeringRateDeg=rate, steeringPressed=pressed, steeringTorque=torque,
                        vEgoRaw=v, vEgo=v, aEgo=0.0)
  return SimpleNamespace(out=out, eac_status=eac_status, eac_error_code=eac_error_code, hands_on_level=1)


def paused_then_resume(cs, desired_angle):
  """Lateral paused (blinker) with the wheel where it is now, then lateral resumes on this frame."""
  erc = ExternalController()
  for _ in range(20):  # the inactive angle request tracks the wheel, filling the rate budget window
    erc._update_torque_active(cs, False, desired_angle)
    erc._update_angle(cs, False, desired_angle)
  erc._update_torque_active(cs, True, desired_angle)
  erc._update_angle(cs, True, desired_angle)
  return erc


class TestAngleResume:
  def test_logged_resume_mid_steer_stays_in_torque(self):
    # AdventurePilot route 234973dc7e0fda30/00000013 seg 3 @12.71 s: blinker off at 33 mph while the driver turned the
    # wheel at ~67 deg/s with 2.3 torque, hands-on not detected yet. Enabling angle there latched EacStatus 4 / error 9.
    erc = paused_then_resume(make_cs(10.7, rate=67., pressed=True, torque=2.3), desired_angle=7.0)
    assert erc.torque_active and not erc.angle_active

  def test_pressed_alone_stays_in_torque(self):
    erc = paused_then_resume(make_cs(10.7, rate=5., pressed=True, torque=1.2), desired_angle=10.0)
    assert erc.torque_active and not erc.angle_active

  def test_fast_wheel_without_press_stays_in_torque(self):
    erc = paused_then_resume(make_cs(10.7, rate=67.), desired_angle=7.0)
    assert erc.torque_active

  def test_settled_wheel_goes_straight_to_angle(self):
    # the normal resume: wheel still, hands light, near what openpilot wants
    erc = paused_then_resume(make_cs(3.0, rate=2.), desired_angle=2.0)
    assert not erc.torque_active and erc.angle_active

  def test_epas_not_ready_stays_in_torque(self):
    erc = paused_then_resume(make_cs(3.0, rate=2., eac_status=3), desired_angle=2.0)
    assert erc.torque_active

  def test_far_from_target_stays_in_torque(self):
    erc = paused_then_resume(make_cs(3.0, rate=2.), desired_angle=30.0)
    assert erc.torque_active
