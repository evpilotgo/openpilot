from types import SimpleNamespace as NS

import numpy as np
import pytest

from opendbc.car.lateral import get_max_angle_vm
from opendbc.car.rivian import ext_controller as ec
from opendbc.car.rivian.values import CarControllerParams as CCP

DT = 0.01


def drive(v0, accel, desired, seconds, a_ego=None):
  """angle commands and speeds while speeding up in a turn"""
  c = ec.ExternalController()
  c.torque_active = False
  v, angle, sent, speeds = v0, 0.0, [], []
  for i in range(round(seconds / DT)):
    want = desired(i * DT)
    a = accel if a_ego is None else a_ego(i * DT)
    c._update_angle(NS(out=NS(vEgoRaw=v, aEgo=a, steeringAngleDeg=angle)), True, want)
    angle = c.apply_angle_last
    sent.append(angle)
    speeds.append(v)
    v += accel * DT
  return c, np.array(sent), np.array(speeds)


def test_noisy_accel_doesnt_shake_the_command():
  # c17ea97dc5472650/00000071 at 1:24: about 10 mph, aEgo between 1.2 and 1.8 m/s^2 at 4 Hz, asking for a steady angle
  # that the EPAS takes at these speeds (290, it was 306 there)
  _, sent, _ = drive(4.3, 0.3, lambda t: min(290.0, 230 * t), 2.2, a_ego=lambda t: 1.5 + 0.3 * np.sin(2 * np.pi * 4 * t))
  back = -np.minimum(np.diff(sent), 0).sum()
  assert back < 1.0, f"the command moved back {back:.1f} deg"


@pytest.mark.parametrize("accel", [0.5, 1.0, 1.5, 2.0, 2.5])
@pytest.mark.parametrize("v0", [1.0, 3.0, 4.0, 5.0, 7.0, 10.0])
@pytest.mark.parametrize("want", [90.0, 130.0, -480.0, 480.0])  # inside the lookahead's blend, just past it, full lock
def test_command_stays_inside_the_lat_accel_limit_while_speeding_up(want, v0, accel):
  # asking for the same angle the whole time: the limit has to pull it down as the speed rises
  c, sent, v = drive(v0, accel, lambda t: want, 6.0)
  sent = np.abs(sent)
  own = np.array([get_max_angle_vm(max(s, 1.0), c.VM_safety, CCP) for s in v])
  panda = np.array([get_max_angle_vm(max(s - 1.0, 1.0), c.VM_safety, CCP) for s in v])  # panda checks 1 m/s slower
  assert (sent - own).max() < 5.0
  assert (sent <= panda).all()


def test_gentle_curves_keep_the_full_second(monkeypatch):
  def sent():
    return drive(20.0, 1.5, lambda t: 59.0 * np.sin(t), 6.0)[1]
  now = sent()
  monkeypatch.setattr(ec, "LAT_ACCEL_LOOKAHEAD_V", [1.0, 1.0])
  np.testing.assert_array_equal(now, sent())
