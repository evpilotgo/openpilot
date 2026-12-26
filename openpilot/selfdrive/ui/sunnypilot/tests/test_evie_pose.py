import pytest

from openpilot.selfdrive.ui.sunnypilot.mici.onroad.evie_pose import (BLIND_SPOT, ENGAGED, GLANCE_TIME, GUARD, HAPPY_TIME, OFF, SIGNAL, WARN,
                                                                     EvieMind, Signals)

DRIVING = {'engaged': True, 'v_ego': 25.}
DT = 0.05


def run(mind, start, seconds, **kw):
  """Feed the same signals for a while, return the last pose"""
  pose = None
  for i in range(round(seconds / DT) + 1):
    pose = mind.update(Signals(**kw), start + i * DT)
  return pose


@pytest.fixture
def cruising():
  """Engaged long enough that the happy squint is over, at t = 10"""
  mind = EvieMind()
  run(mind, 5., 5., **DRIVING)
  return mind


def test_disengaged_is_grey_and_never_unsure():
  pose = EvieMind().update(Signals(v_ego=25., confidence=0.), 1.)
  assert (pose.color, pose.tilt, pose.edge) == (OFF, 0., None)


def test_happy_after_engaging():
  mind = EvieMind()
  mind.update(Signals(v_ego=25.), 1.)
  assert mind.update(Signals(**DRIVING), 2.).smile > .5
  assert mind.update(Signals(**DRIVING), 2. + HAPPY_TIME + .1).smile < .2


@pytest.mark.parametrize("yaw", [-.2, .2])
def test_looks_into_the_curve(cruising, yaw):
  pose = cruising.update(Signals(yaw_ahead=yaw, **DRIVING), 10.)
  assert pose.gaze_x * yaw > 0 and abs(pose.gaze_x) > .5 and pose.roll * yaw > 0


def test_steering_wheel_counts_only_at_parking_speeds(cruising):
  # steering angle is positive left
  assert cruising.update(Signals(engaged=True, v_ego=3., steering_angle=200.), 10.).gaze_x < -.5
  assert cruising.update(Signals(engaged=True, v_ego=25., steering_angle=200.), 10.1).gaze_x == 0.


def test_hard_brake_is_instant_and_holds(cruising):
  pose = cruising.update(Signals(engaged=True, v_ego=15., a_ego=-5.), 10.)
  assert pose.snap and pose.color == WARN and pose.open > 1.2
  assert cruising.update(Signals(engaged=True, v_ego=14., a_ego=0.), 10.5).snap
  assert not cruising.update(Signals(engaged=True, v_ego=14., a_ego=0.), 11.5).snap


def test_ordinary_regen_only_dips(cruising):
  pose = cruising.update(Signals(engaged=True, v_ego=15., a_ego=-2.5), 10.)
  assert not pose.snap and pose.gaze_y > .4 and pose.color == ENGAGED


def test_hard_brake_wins_over_blind_spot_but_keeps_its_marker(cruising):
  pose = cruising.update(Signals(engaged=True, v_ego=15., a_ego=-5., left_blind_spot=True), 10.)
  assert pose.snap and pose.edge == (BLIND_SPOT, -1)


def test_blind_spot_glance_ends_but_the_marker_stays(cruising):
  assert cruising.update(Signals(right_blind_spot=True, **DRIVING), 10.).gaze_x == 1.
  pose = run(cruising, 10.05, GLANCE_TIME + .2, right_blind_spot=True, **DRIVING)
  assert pose.gaze_x == 0. and pose.edge == (BLIND_SPOT, 1)


def test_blinker(cruising):
  pose = cruising.update(Signals(left_blinker=True, **DRIVING), 10.)
  assert pose.gaze_x == -1. and pose.edge == (SIGNAL, -1)
  # a car on that side takes the marker, one on the other side doesn't
  assert cruising.update(Signals(left_blinker=True, left_blind_spot=True, **DRIVING), 10.1).edge == (BLIND_SPOT, -1)
  assert cruising.update(Signals(left_blinker=True, right_blind_spot=True, **DRIVING), 10.2).edge == (SIGNAL, -1)


def test_hazards_are_not_a_lane_change(cruising):
  pose = cruising.update(Signals(left_blinker=True, right_blinker=True, **DRIVING), 10.)
  assert pose.gaze_x == 0. and pose.edge is None


def test_lane_guard_marks_the_side_it_pushes_away_from(cruising):
  pose = cruising.update(Signals(guard_push=.5, **DRIVING), 10.)
  assert pose.edge == (GUARD, -1) and pose.gaze_x > 0


def test_unsure_when_confidence_drops(cruising):
  assert cruising.update(Signals(confidence=.9, **DRIVING), 10.).tilt == 0.
  pose = cruising.update(Signals(confidence=.1, **DRIVING), 10.1)
  assert pose.tilt < -.5 and pose.color == WARN


def test_stopped_then_the_lead_leaves(cruising):
  stopped = {'engaged': True, 'standstill': True, 'lead_distance': 5.}
  assert run(cruising, 10., 3., **stopped).lid > .3
  assert run(cruising, 13.1, .5, lead_speed=2., **stopped).gaze_y < -.3
  # only once per departure
  assert run(cruising, 13.7, 4., lead_speed=2., **stopped).lid > .3


def test_no_go_time_without_a_lead(cruising):
  assert run(cruising, 10., 5., engaged=True, standstill=True).gaze_y == 0.
