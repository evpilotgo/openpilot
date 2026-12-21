from types import SimpleNamespace

import pytest

from openpilot.selfdrive.ui.sunnypilot.mici.onroad.lane_guard_bar import AMBER, ARMED, EDGE, LINE, PAUSED, RED, UNGUARDED, lane_guard_view

V_55MPH = 24.6
RIVIAN_FULL_SCALE = 0.4


def state(**kw):
  d = {'active': True, 'curvature': 0., 'source': 'none', 'pausedReason': 'none',
       'leftLineGuarded': True, 'rightLineGuarded': True, 'leftEdgeGuarded': False, 'rightEdgeGuarded': False}
  return SimpleNamespace(**(d | kw))


def test_armed():
  v = lane_guard_view(state(), V_55MPH, RIVIAN_FULL_SCALE)
  assert (v.push, v.color, v.left, v.right) == (0., None, ARMED, ARMED)


def test_pushing_right_off_the_left_line_lights_the_left_mark_amber():
  v = lane_guard_view(state(curvature=0.0004, source='laneLine'), V_55MPH, RIVIAN_FULL_SCALE)
  assert v.push == pytest.approx(0.0004 * V_55MPH ** 2 / RIVIAN_FULL_SCALE)
  assert (v.color, v.left, v.right) == (AMBER, LINE, ARMED)


def test_pushing_left_off_a_right_edge_lights_the_right_mark_red():
  v = lane_guard_view(state(curvature=-0.0006, source='roadEdge', rightEdgeGuarded=True), V_55MPH, RIVIAN_FULL_SCALE)
  assert v.push < 0 and (v.color, v.left, v.right) == (RED, ARMED, EDGE)


def test_push_is_clamped_to_full_scale():
  assert lane_guard_view(state(curvature=0.01, source='laneLine'), V_55MPH, RIVIAN_FULL_SCALE).push == 1.


def test_paused_shows_dashes_and_no_push():
  v = lane_guard_view(state(active=False, pausedReason='laneChange', curvature=0.0004, source='laneLine'), V_55MPH, RIVIAN_FULL_SCALE)
  assert (v.push, v.color, v.left, v.right) == (0., None, PAUSED, PAUSED)


def test_unguarded_side_is_faint():
  v = lane_guard_view(state(rightLineGuarded=False), V_55MPH, RIVIAN_FULL_SCALE)
  assert (v.left, v.right) == (ARMED, UNGUARDED)


def test_tiny_push_does_not_light_a_side():
  v = lane_guard_view(state(curvature=0.000005, source='laneLine'), V_55MPH, RIVIAN_FULL_SCALE)
  assert v.color is None and v.left == ARMED
