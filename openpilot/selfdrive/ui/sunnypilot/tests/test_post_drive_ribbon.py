import math

import numpy as np
import pytest

from openpilot.selfdrive.ui.sunnypilot.post_drive.recorder import Drive
from openpilot.selfdrive.ui.sunnypilot.post_drive.scenes import Ribbon

N = 300
S = np.linspace(0, 9000, N)
TURN = np.linspace(0, 2 * math.pi, N)
ROUTES = {
  "straight": np.column_stack((S, S * 0.0)),
  "corner": np.column_stack((np.minimum(S, 6000), np.maximum(S - 6000, 0))),
  "loop": np.column_stack((np.cos(TURN), np.sin(TURN))) * 1400,
  "there and back": np.column_stack((np.minimum(S, 9000 - S), S * 0.0)),
}


@pytest.fixture(params=ROUTES)
def ribbon(request):
  return Ribbon(Drive(np.arange(N) * 2.0, S, np.ones(N, int), ROUTES[request.param]))


def test_turns_once_around():
  start = 5.0
  drawn = Ribbon.yaw(start, start)
  assert 0 < drawn < 0.4
  after = [Ribbon.yaw(start + t, start) for t in np.linspace(0, 20, 401)]
  assert (np.diff(after) > 0).all()
  assert np.diff(after).max() < 2 * math.pi / Ribbon.TURN_TIME * 0.0501  # never a jump
  assert Ribbon.yaw(start + 1 + Ribbon.TURN_TIME, start) - Ribbon.yaw(start + 1, start) == pytest.approx(2 * math.pi, rel=.1)


def test_fits_while_it_is_drawn(ribbon):
  xy = np.concatenate((ribbon._xy, ribbon._xy))
  height = np.concatenate((np.zeros(len(ribbon._xy)), ribbon._height * Ribbon.HEIGHT))
  for t in np.linspace(0, 5, 6):
    seen = ribbon._view(xy, height, Ribbon.yaw(t, 5.0))
    assert (seen >= ribbon._low - 0.01).all() and (seen <= ribbon._high + 0.01).all()


def test_ground_stays_in_front_of_the_camera(ribbon):
  for yaw in np.linspace(0, 2 * math.pi, 73):
    points = ribbon._grid.reshape(-1, 2)
    away = points[:, 0] * math.sin(yaw) + points[:, 1] * math.cos(yaw)
    assert (Ribbon.DISTANCE + away * math.cos(Ribbon.PITCH)).min() > 0.05
