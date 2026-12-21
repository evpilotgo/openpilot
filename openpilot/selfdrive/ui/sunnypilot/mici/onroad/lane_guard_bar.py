"""Lane Guard on the torque bar: the same design as RiView's, sized for the comma four.

- A band on its own thin track just above the torque bar fills from the centre toward Lane Guard's push: amber when
  pushing away from a lane line, red for a road edge. The half of the torque bar on the pushed-from side is tinted
  the same colour, behind the torque fill.
- A centre detent spans the bar and the band track.
- Painted-line marks just past each end of the bar: grey while that side is guarded, amber or red with a glow on the
  side being pushed away from, dashed while Lane Guard is paused, faint when nothing is guarded on that side.
- Only while Lane Guard is enabled and openpilot is steering; otherwise the plain torque bar.

Data: carControlSP.laneGuard from controlsd (selfdrive/controls/lib/lane_guard.py).
"""
import math
from dataclasses import dataclass

import numpy as np
import raylib_nb as rl

from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.selfdrive.controls.lib.lane_guard import STOCK, TUNES
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.lib.polygon import draw_polygon

AMBER = (255, 176, 32)
RED = (255, 77, 77)
WHITE = (255, 255, 255)
PUSH_MIN = 0.02  # fraction of full scale before a side counts as pushed from

ARMED, LINE, EDGE, PAUSED, UNGUARDED = range(5)


@dataclass(frozen=True)
class LaneGuardView:
  push: float          # -1..1 of the tune's full lateral accel, positive pushes right (away from the left)
  color: tuple | None  # band and tint colour, None when not pushing
  left: int            # mark state per side
  right: int


def lane_guard_view(lg, v_ego: float, full_scale: float) -> LaneGuardView:
  push = float(np.clip(lg.curvature * v_ego ** 2 / full_scale, -1., 1.)) if lg.active else 0.
  source = str(lg.source)
  color = (RED if source == 'roadEdge' else AMBER) if abs(push) >= PUSH_MIN and source != 'none' else None
  paused = str(lg.pausedReason) != 'none'

  def mark(side_pushed_from: bool, line: bool, edge: bool) -> int:
    if color is not None and side_pushed_from:
      return EDGE if color == RED else LINE
    if paused:
      return PAUSED
    return ARMED if (line or edge) else UNGUARDED

  return LaneGuardView(push, color,
                       mark(push > 0, lg.leftLineGuarded, lg.leftEdgeGuarded),
                       mark(push < 0, lg.rightLineGuarded, lg.rightEdgeGuarded))


def _rgba(rgb, a: float) -> rl.Color:
  return rl.Color(rgb[0], rgb[1], rgb[2], int(255 * max(0., min(1., a))))


class LaneGuardOverlay:
  def __init__(self):
    self._push = FirstOrderFilter(0., 0.1, 1 / gui_app.target_fps)
    self._alpha = FirstOrderFilter(0., 0.15, 1 / gui_app.target_fps)
    self.view: LaneGuardView | None = None

  def update(self):
    sm = ui_state.sm
    if 'carControlSP' not in sm.data or not sm.seen['carControlSP']:
      self.view = None
      self._alpha.update(0.)
      return
    lg = sm['carControlSP'].laneGuard
    shown = lg.enabled and sm['carControl'].latActive
    full_scale = TUNES.get(ui_state.CP.brand, STOCK).max_lat_accel if ui_state.CP else STOCK.max_lat_accel
    view = lane_guard_view(lg, sm['carState'].vEgo, full_scale)
    self._push.update(view.push)
    self._alpha.update(1. if shown else 0.)
    self.view = view if shown or self._alpha.x > 0.01 else None

  @property
  def alpha(self) -> float:
    return self._alpha.x

  def draw_tint(self, rect, offset, arc_pts, mid_r: float, height: float, a_start: float, a_end: float, alpha: float):
    """Behind the torque fill: tint the half of the bar on the side being pushed away from."""
    v = self.view
    if v is None or v.color is None:
      return
    a_mid = (a_start + a_end) / 2
    a0, a1 = (a_start, a_mid) if self._push.x > 0 else (a_mid, a_end)
    draw_polygon(rect, arc_pts(mid_r, height, a0, a1) + offset, color=_rgba(v.color, 0.38 * alpha * self.alpha))

  def draw(self, rect, offset, arc_pts, mid_r: float, height: float, a_start: float, a_end: float, alpha: float,
           scale: float):
    """Over the torque bar: band track and band above it, the centre detent and the end marks."""
    v = self.view
    if v is None:
      return
    a = alpha * self.alpha
    t0 = 14 * scale                       # the bar's resting thickness, so the layout doesn't move with torque
    band_w = 0.5 * t0
    band_r = mid_r + height / 2 + 3.5 * scale + band_w / 2
    a_mid = (a_start + a_end) / 2
    half = (a_end - a_start) / 2

    # band track, then the band from the centre toward the push
    draw_polygon(rect, arc_pts(band_r, band_w, a_start, a_end, cap_radius=band_w / 2) + offset, color=_rgba(WHITE, 0.1 * a))
    push = self._push.x
    if v.color is not None and abs(push) * half > 0.05:
      a1 = a_mid + half * push
      draw_polygon(rect, arc_pts(band_r, band_w + 2.5 * scale, a_mid, a1, cap_radius=band_w / 2 + 1.25 * scale) + offset,
                   color=rl.Color(0, 0, 0, int(255 * 0.6 * a)))
      draw_polygon(rect, arc_pts(band_r, band_w, a_mid, a1, cap_radius=band_w / 2) + offset, color=_rgba(v.color, a))

    span_bot = mid_r - height / 2
    span_top = band_r + band_w / 2
    cx, cy = float(offset[0]), float(offset[1])

    def radial(ang_deg: float, r0: float, r1: float, width: float, color: rl.Color):
      c, s = math.cos(math.radians(ang_deg)), math.sin(math.radians(ang_deg))
      rl.draw_line_ex(rl.Vector2(cx + c * r0, cy + s * r0), rl.Vector2(cx + c * r1, cy + s * r1), width, color)

    # centre detent across the bar and the band track
    radial(a_mid, span_bot - 2 * scale, span_top + 2 * scale, 3 * scale, _rgba(WHITE, a))

    # end marks, just past each end of the bar
    mark_gap = math.degrees(1.15 * t0 / mid_r)
    r0, r1 = span_bot - 3.5 * scale, span_top + 3.5 * scale
    width = 0.6 * t0
    for ang, state in ((a_start - mark_gap, v.left), (a_end + mark_gap, v.right)):
      if state in (LINE, EDGE):
        rgb = RED if state == EDGE else AMBER
        radial(ang, r0, r1, width + 1.6 * t0, _rgba(rgb, 0.35 * a))
        radial(ang, r0, r1, width, _rgba(rgb, a))
      elif state == PAUSED:
        dash, gap, r = 5.5 * scale, 4.5 * scale, r0
        while r < r1:
          radial(ang, r, min(r + dash, r1), width, _rgba(WHITE, 0.6 * a))
          r += dash + gap
      else:
        radial(ang, r0, r1, width, _rgba(WHITE, (0.45 if state == ARMED else 0.15) * a))
