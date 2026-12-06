import unittest

from openpilot.cereal import log

from openpilot.sunnypilot.selfdrive.controls.lib.lane_turn_gain import (
  LaneTurnGain, TurnDirection, TURN_GAIN, TURN_GAIN_RIGHT, TURN_GAIN_MIN_CURVATURE, TURN_GAIN_MAX_CURVATURE,
  TURN_GAIN_MAX_CURVATURE_RIGHT, TURN_GAIN_SPEED_BP, TURN_GAIN_RANGE,
)

LEFT, RIGHT, NONE = TurnDirection.turnLeft, TurnDirection.turnRight, TurnDirection.none
FULL_BLEND_FRAMES = 60  # > 0.5 s at 100 Hz


def settle(g, k, v, direction, active=True, frames=FULL_BLEND_FRAMES):
  out = None
  for _ in range(frames):
    out = g.update(k, v, direction, active)
  return out


class TestLaneTurnGain(unittest.TestCase):
  def test_left_turn_tightened(self):
    # left = negative curvature
    k = -0.08
    out = settle(LaneTurnGain(), k, 3.0, LEFT)
    expected = k - (TURN_GAIN - 1.0) * (abs(k) - TURN_GAIN_MIN_CURVATURE)
    self.assertAlmostEqual(out, expected, places=6)
    self.assertLess(out, k)

  def test_right_turn_tightened(self):
    k = 0.08
    out = settle(LaneTurnGain(), k, 3.0, RIGHT)
    self.assertAlmostEqual(out, k + (TURN_GAIN_RIGHT - 1.0) * (k - TURN_GAIN_MIN_CURVATURE), places=6)

  def test_no_turn_desire_no_change(self):
    self.assertEqual(settle(LaneTurnGain(), -0.08, 3.0, NONE), -0.08)

  def test_not_active_no_change(self):
    self.assertEqual(settle(LaneTurnGain(), -0.08, 3.0, LEFT, active=False), -0.08)

  def test_stale_turn_direction_no_change(self):
    self.assertEqual(settle(LaneTurnGain(), -0.08, 3.0, None), -0.08)

  def test_opposite_direction_untouched(self):
    # left signal, model curving right (e.g. lining up before the turn): leave it
    self.assertEqual(settle(LaneTurnGain(), 0.05, 3.0, LEFT), 0.05)

  def test_small_curvature_untouched(self):
    # lane keeping and slight pre-steer toward the turn
    self.assertEqual(settle(LaneTurnGain(), -0.015, 3.0, LEFT), -0.015)

  def test_fades_out_with_speed(self):
    self.assertEqual(settle(LaneTurnGain(), -0.05, TURN_GAIN_SPEED_BP[-1] + 0.5, LEFT), -0.05)
    mid = settle(LaneTurnGain(), -0.05, sum(TURN_GAIN_SPEED_BP) / 2, LEFT)
    full = settle(LaneTurnGain(), -0.05, 2.0, LEFT)
    self.assertLess(full, mid)
    self.assertLess(mid, -0.05)

  def test_blends_in_smoothly(self):
    g = LaneTurnGain()
    outs = [g.update(-0.08, 3.0, LEFT, True) for _ in range(FULL_BLEND_FRAMES)]
    steps = [abs(b - a) for a, b in zip(outs, outs[1:], strict=False)]
    self.assertLess(max(steps), 0.0005)  # no step in the command
    self.assertLess(outs[-1], outs[0])

  def test_blends_out_when_blinker_cancels(self):
    g = LaneTurnGain()
    on = settle(g, -0.08, 3.0, LEFT)
    first_off = g.update(-0.08, 3.0, NONE, True)
    self.assertLess(abs(first_off - on), 0.0005)  # no jump when the turn desire ends
    off = settle(g, -0.08, 3.0, NONE)
    self.assertEqual(off, -0.08)

  def test_gain_capped(self):
    # tight model turn: the gain stops at the cap
    out = settle(LaneTurnGain(), -0.13, 3.0, LEFT)
    self.assertAlmostEqual(out, -TURN_GAIN_MAX_CURVATURE, places=6)
    # the model alone past the cap: untouched
    self.assertEqual(settle(LaneTurnGain(), -0.16, 3.0, LEFT), -0.16)

  def test_right_gets_more_than_left(self):
    k = 0.08
    right = settle(LaneTurnGain(), k, 3.0, RIGHT)
    left = -settle(LaneTurnGain(), -k, 3.0, LEFT)
    self.assertGreater(right, left)
    self.assertAlmostEqual(left, k + (TURN_GAIN - 1.0) * (k - TURN_GAIN_MIN_CURVATURE), places=6)

  def test_right_cap(self):
    self.assertAlmostEqual(settle(LaneTurnGain(), 0.13, 3.0, RIGHT), TURN_GAIN_MAX_CURVATURE_RIGHT, places=6)
    self.assertEqual(settle(LaneTurnGain(), 0.17, 3.0, RIGHT), 0.17)

  def test_enum_read_from_message(self):
    # controlsd gets the direction from a capnp reader, not a plain int: this is what failed on the first drive
    for name, k in (('turnLeft', -0.08), ('turnRight', 0.08)):
      msg = log.Event.new_message()
      msg.init('modelDataV2SP')
      msg.modelDataV2SP.laneTurnDirection = name
      with log.Event.from_bytes(msg.to_bytes()) as ev:
        direction = ev.modelDataV2SP.laneTurnDirection
        out = settle(LaneTurnGain(), k, 3.0, direction)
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

  def test_peak_lateral_accel_reasonable(self):
    # tightest model turn on the route: 0.151 at 5.3 mph -> stays well inside the ISO limits clip_curvature enforces
    v = 5.3 * 0.44704
    out = settle(LaneTurnGain(), -0.151, v, LEFT)
    self.assertLess(abs(out) * v * v, 1.5)


if __name__ == "__main__":
  unittest.main()
