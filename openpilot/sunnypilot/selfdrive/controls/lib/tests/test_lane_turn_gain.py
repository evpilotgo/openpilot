import unittest

from openpilot.cereal import log

import numpy as np

from openpilot.sunnypilot.selfdrive.controls.lib.lane_turn_gain import (
  LaneTurnGain, TurnDirection, TURN_GAIN, TURN_GAIN_RIGHT, TURN_GAIN_MIN_CURVATURE, TURN_GAIN_MAX_CURVATURE,
  TURN_GAIN_MAX_CURVATURE_RIGHT, TURN_GAIN_SPEED_BP, TURN_GAIN_RANGE, TURN_PLAN_LEAD, TURN_PLAN_MAX_CURVATURE,
  TURN_PLAN_SPEED_BP, plan_curvature,
)

LEFT, RIGHT, NONE = TurnDirection.turnLeft, TurnDirection.turnRight, TurnDirection.none
FULL_BLEND_FRAMES = 60  # > 0.5 s at 100 Hz
G_LEFT, G_RIGHT = 1.3, 1.5  # the gain tests run with the gains that were the old defaults


def gained():
  g = LaneTurnGain()
  g.set_gains(G_LEFT, G_RIGHT)
  return g


def settle(g, k, v, direction, active=True, frames=FULL_BLEND_FRAMES, plan_k=None):
  out = None
  for _ in range(frames):
    out = g.update(k, v, direction, active, plan_k)
  return out


class TestLaneTurnGain(unittest.TestCase):
  def test_left_turn_tightened(self):
    # left = negative curvature
    k = -0.08
    out = settle(gained(), k, 3.0, LEFT)
    expected = k - (G_LEFT - 1.0) * (abs(k) - TURN_GAIN_MIN_CURVATURE)
    self.assertAlmostEqual(out, expected, places=6)
    self.assertLess(out, k)

  def test_right_turn_tightened(self):
    k = 0.08
    out = settle(gained(), k, 3.0, RIGHT)
    self.assertAlmostEqual(out, k + (G_RIGHT - 1.0) * (k - TURN_GAIN_MIN_CURVATURE), places=6)

  def test_no_turn_desire_no_change(self):
    self.assertEqual(settle(gained(), -0.08, 3.0, NONE), -0.08)

  def test_not_active_no_change(self):
    self.assertEqual(settle(gained(), -0.08, 3.0, LEFT, active=False), -0.08)

  def test_stale_turn_direction_no_change(self):
    self.assertEqual(settle(gained(), -0.08, 3.0, None), -0.08)

  def test_opposite_direction_untouched(self):
    # left signal, model curving right (e.g. lining up before the turn): leave it
    self.assertEqual(settle(gained(), 0.05, 3.0, LEFT), 0.05)

  def test_small_curvature_untouched(self):
    # lane keeping and slight pre-steer toward the turn
    self.assertEqual(settle(gained(), -0.015, 3.0, LEFT), -0.015)

  def test_fades_out_with_speed(self):
    self.assertEqual(settle(gained(), -0.05, TURN_GAIN_SPEED_BP[-1] + 0.5, LEFT), -0.05)
    mid = settle(gained(), -0.05, sum(TURN_GAIN_SPEED_BP) / 2, LEFT)
    full = settle(gained(), -0.05, 2.0, LEFT)
    self.assertLess(full, mid)
    self.assertLess(mid, -0.05)

  def test_blends_in_smoothly(self):
    g = gained()
    outs = [g.update(-0.08, 3.0, LEFT, True) for _ in range(FULL_BLEND_FRAMES)]
    steps = [abs(b - a) for a, b in zip(outs, outs[1:], strict=False)]
    self.assertLess(max(steps), 0.0005)  # no step in the command
    self.assertLess(outs[-1], outs[0])

  def test_blends_out_when_blinker_cancels(self):
    g = gained()
    on = settle(g, -0.08, 3.0, LEFT)
    first_off = g.update(-0.08, 3.0, NONE, True)
    self.assertLess(abs(first_off - on), 0.0005)  # no jump when the turn desire ends
    off = settle(g, -0.08, 3.0, NONE)
    self.assertEqual(off, -0.08)

  def test_gain_capped(self):
    # tight model turn: the gain stops at the cap
    out = settle(gained(), -0.13, 3.0, LEFT)
    self.assertAlmostEqual(out, -TURN_GAIN_MAX_CURVATURE, places=6)
    # the model alone past the cap: untouched
    self.assertEqual(settle(gained(), -0.16, 3.0, LEFT), -0.16)

  def test_right_gets_more_than_left(self):
    k = 0.08
    right = settle(gained(), k, 3.0, RIGHT)
    left = -settle(gained(), -k, 3.0, LEFT)
    self.assertGreater(right, left)
    self.assertAlmostEqual(left, k + (G_LEFT - 1.0) * (k - TURN_GAIN_MIN_CURVATURE), places=6)

  def test_right_cap(self):
    self.assertAlmostEqual(settle(gained(), 0.13, 3.0, RIGHT), TURN_GAIN_MAX_CURVATURE_RIGHT, places=6)
    self.assertEqual(settle(gained(), 0.17, 3.0, RIGHT), 0.17)

  def test_enum_read_from_message(self):
    # controlsd gets the direction from a capnp reader, not a plain int: this is what failed on the first drive
    for name, k in (('turnLeft', -0.08), ('turnRight', 0.08)):
      msg = log.Event.new_message()
      msg.init('modelDataV2SP')
      msg.modelDataV2SP.laneTurnDirection = name
      with log.Event.from_bytes(msg.to_bytes()) as ev:
        direction = ev.modelDataV2SP.laneTurnDirection
        out = settle(gained(), k, 3.0, direction)
      self.assertGreater(abs(out), abs(k), name)

  def test_user_gains(self):
    g = LaneTurnGain()
    g.set_gains(1.1, 1.7)
    k = 0.08
    self.assertAlmostEqual(settle(g, -k, 3.0, LEFT), -(k + 0.1 * (k - TURN_GAIN_MIN_CURVATURE)), places=6)
    g2 = LaneTurnGain()
    g2.set_gains(1.1, 1.7)
    self.assertAlmostEqual(settle(g2, k, 3.0, RIGHT), k + 0.7 * (k - TURN_GAIN_MIN_CURVATURE), places=6)

  def test_user_gain_1_is_off(self):
    g = LaneTurnGain()
    g.set_gains(1.0, 1.0)
    self.assertEqual(settle(g, 0.08, 3.0, RIGHT), 0.08)

  def test_user_gains_clamped(self):
    g = LaneTurnGain()
    g.set_gains(5.0, 0.2)
    self.assertEqual((g.gain_left, g.gain_right), (TURN_GAIN_RANGE[1], TURN_GAIN_RANGE[0]))
    g.set_gains(float('nan'), float('inf'))
    self.assertEqual((g.gain_left, g.gain_right), (TURN_GAIN, TURN_GAIN_RIGHT))

  def test_defaults_are_off(self):
    self.assertEqual((TURN_GAIN, TURN_GAIN_RIGHT), (1.0, 1.0))
    self.assertEqual(settle(LaneTurnGain(), 0.08, 3.0, RIGHT), 0.08)

  # follow the plan

  def test_plan_curvature_from_model_plan(self):
    t = np.linspace(0, 10, 33)
    vel = np.full(33, 4.0)
    yaw = np.where(t < 0.5, 0.1, 0.4)  # yaw rate rising ahead
    self.assertAlmostEqual(plan_curvature(t, yaw, vel), 0.4 / 4.0, places=6)
    self.assertAlmostEqual(plan_curvature(t, yaw, np.full(33, 0.2)), 0.4, places=6)  # speed floored at 1 m/s
    self.assertIsNone(plan_curvature([], [], []))
    self.assertIsNone(plan_curvature(t, yaw[:5], vel))

  def test_follows_plan_into_the_turn(self):
    # route 0000009e seg 16 before the driver steered: action 0.019, plan ahead 0.076
    self.assertAlmostEqual(settle(LaneTurnGain(), 0.019, 4.0, RIGHT, plan_k=0.076), 0.076, places=6)
    self.assertAlmostEqual(settle(LaneTurnGain(), -0.025, 3.5, LEFT, plan_k=-0.072), -0.072, places=6)

  def test_plan_never_loosens(self):
    # the plan bending less than the action: keep the action
    self.assertEqual(settle(LaneTurnGain(), 0.09, 4.0, RIGHT, plan_k=0.05), 0.09)
    # plan bending the other way
    self.assertEqual(settle(LaneTurnGain(), 0.03, 4.0, RIGHT, plan_k=-0.08), 0.03)

  def test_plan_ignored_for_lane_keeping(self):
    self.assertEqual(settle(LaneTurnGain(), 0.004, 4.0, RIGHT, plan_k=0.015), 0.004)

  def test_plan_needs_turn_desire(self):
    self.assertEqual(settle(LaneTurnGain(), 0.02, 4.0, NONE, plan_k=0.1), 0.02)
    self.assertEqual(settle(LaneTurnGain(), 0.02, 4.0, RIGHT, active=False, plan_k=0.1), 0.02)
    self.assertEqual(settle(LaneTurnGain(), 0.02, 4.0, RIGHT, plan_k=None), 0.02)

  def test_plan_capped(self):
    self.assertAlmostEqual(settle(LaneTurnGain(), 0.05, 3.0, RIGHT, plan_k=0.3), TURN_PLAN_MAX_CURVATURE, places=6)
    # the action alone past the cap is left alone
    self.assertEqual(settle(LaneTurnGain(), 0.19, 3.0, RIGHT, plan_k=0.3), 0.19)

  def test_plan_speed_window(self):
    full = settle(LaneTurnGain(), 0.02, TURN_PLAN_SPEED_BP[0], RIGHT, plan_k=0.1)
    mid = settle(LaneTurnGain(), 0.02, sum(TURN_PLAN_SPEED_BP) / 2, RIGHT, plan_k=0.1)
    off = settle(LaneTurnGain(), 0.02, TURN_PLAN_SPEED_BP[1] + 0.5, RIGHT, plan_k=0.1)
    self.assertAlmostEqual(full, 0.1, places=6)  # full strength up to ~12 mph
    self.assertLess(mid, full)
    self.assertGreater(mid, 0.02)
    self.assertEqual(off, 0.02)

  def test_plan_blends_in_and_out(self):
    g = LaneTurnGain()
    outs = [g.update(0.02, 4.0, RIGHT, True, 0.1) for _ in range(FULL_BLEND_FRAMES)]
    steps = [abs(b - a) for a, b in zip(outs, outs[1:], strict=False)]
    self.assertLess(max(steps), 0.002)
    first_off = g.update(0.02, 4.0, NONE, True, 0.1)
    self.assertLess(abs(first_off - outs[-1]), 0.002)

  def test_plan_then_gain(self):
    # with a gain set, it applies on top of the plan
    k = settle(gained(), 0.02, 3.0, RIGHT, plan_k=0.1)
    self.assertAlmostEqual(k, min(0.1 + (G_RIGHT - 1.0) * (0.1 - TURN_GAIN_MIN_CURVATURE), max(0.1, TURN_GAIN_MAX_CURVATURE_RIGHT)), places=6)

  def test_plan_lead_reasonable(self):
    self.assertTrue(0.3 <= TURN_PLAN_LEAD <= 1.0)

  def test_peak_lateral_accel_reasonable(self):
    # tightest model turn on the route: 0.151 at 5.3 mph -> stays well inside the ISO limits clip_curvature enforces
    v = 5.3 * 0.44704
    out = settle(gained(), -0.151, v, LEFT)
    self.assertLess(abs(out) * v * v, 1.5)


if __name__ == "__main__":
  unittest.main()
