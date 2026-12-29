import pytest

from openpilot.selfdrive.ui.sunnypilot.post_drive.pager import HOLD, Pager

FPS = 20


class Run:
  def __init__(self, pages):
    self.pager = Pager(FPS, 500)
    self.pager.reset(pages, 10.0)
    self.now = 100.0

  def wait(self, seconds):
    for _ in range(round(seconds * FPS)):
      self.now += 1 / FPS
      self.shown = self.pager.update(self.now)
    return self.pager.page

  def drag(self, x, dx, dy=0):
    self.pager.press(x, 100)
    self.pager.release(x + dx, 100 + dy)
    return self.wait(1)


def test_goes_round_by_itself():
  run = Run(3)
  assert run.wait(9.5) == 0  # still being drawn
  assert run.wait(1.5) == 1
  assert run.wait(HOLD) == 2
  assert run.wait(HOLD) == 0
  assert run.wait(HOLD) == 1


def test_always_moves_on_to_the_right():
  run = Run(2)
  for _ in range(round(40 * FPS)):
    run.wait(1 / FPS)
    assert all(-1 < right < 1 for _, right in run.shown)
    if len(run.shown) == 2:
      assert run.shown[0][1] < 0 < run.shown[1][1] and run.shown[0][0] != run.shown[1][0]


def test_stays_after_a_touch():
  run = Run(3)
  assert run.drag(400, -200) == 1
  assert run.wait(60) == 1


@pytest.mark.parametrize("x, dx, dy, page", [(400, -200, 0, 2), (100, 200, 0, 0), (50, 0, 0, 0), (300, 3, 2, 2), (250, 10, 150, 1), (250, 25, 0, 1)])
def test_swipe_and_tap(x, dx, dy, page):
  run = Run(3)
  run.drag(400, -200)
  assert run.drag(x, dx, dy) == page


def test_one_page_stays():
  run = Run(1)
  assert run.wait(60) == 0 and run.shown == [(0, 0.0)]
  assert run.drag(400, -200) == 0 and run.shown == [(0, 0.0)]
