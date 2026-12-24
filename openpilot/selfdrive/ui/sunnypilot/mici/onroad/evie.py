"""Evie Mode: a friendly pair of eyes in place of the road view on the comma four, for when RiView shows the road.

evie_pose.py decides what the eyes do, this file reads the messages and draws. Alerts are still drawn by the stock
AlertRenderer: the eyes leave the screen for them, or shrink below the few that take one line.
"""
import math
import random
import time
from dataclasses import replace
from enum import IntEnum
import numpy as np
import raylib_nb as rl

from openpilot.common.constants import CV
from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.selfdrive.controls.lib.lane_guard import STOCK, TUNES
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.evie_pose import (BLIND_SPOT, ENGAGED, GUARD, OFF, POSE_FIELDS, SIGNAL, WARN,
                                                                     EvieMind, Pose, Signals)
from openpilot.selfdrive.ui.sunnypilot.mici.onroad.lane_guard_bar import lane_guard_view
from openpilot.selfdrive.ui.sunnypilot.onroad.lateral_mode import lateral_mode
from openpilot.selfdrive.ui.ui_state import ui_state, UIStatus
from openpilot.system.ui.lib.application import gui_app, FontWeight
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.lib.polygon import draw_polygon
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.widgets import Widget
from openpilot.system.webrtc.viewer import viewer_watching


class EvieMode(IntEnum):
  OFF = 0
  WITH_RIVIEW = 1
  ALWAYS = 2


class EvieStyle(IntEnum):
  ROUND = 0
  BRIGHT = 1
  DOTS = 2


VIEWER_CHECK_INTERVAL = 0.25  # s
VIEWER_HOLD = 3.0  # s RiView has to be watching before the eyes replace the road
YAW_AHEAD_IDX = 16  # 2.5 s into the model's plan
SMALL_ALERTS = ('laneChange', 'driverDistracted1')  # one line at the top, leaves room for small eyes
STERN = {'gaze_x': 0., 'gaze_y': 0., 'roll': 0., 'open': 1., 'lid': .2, 'tilt': .5, 'smile': 0., 'pupil': 1., 'color': WARN, 'edge': None, 'snap': False}

W, H = 536, 240
EYE_W, EYE_H, EYE_SPACING = 128, 142, 88
IRIS_R = 43
DOT_SPACING, DOT_R = 13, 4.8
GREEN = (75, 227, 154)
GREY = (141, 149, 146)
AMBER = (255, 176, 32)
SCLERA = rl.Color(244, 247, 242, 255)
PUPIL = rl.Color(12, 17, 16, 255)
PILL_BG = rl.Color(42, 47, 51, 255)
PILL_LABEL = rl.Color(185, 192, 196, 255)
PILL_DIM = rl.Color(141, 149, 146, 255)
SIGN_TEXT = rl.Color(17, 17, 17, 255)
PILL_SHIFT, PILL_SHRINK = 34, .12

_SWEEP = np.sin(np.linspace(-math.pi / 2, math.pi / 2, 33))  # x samples, denser where the curves are steep

_DOT_GRID = np.stack(np.meshgrid((np.arange(-20, 20) + .5) * DOT_SPACING, (np.arange(-9, 9) + .5) * DOT_SPACING), axis=-1).reshape(-1, 2)

_DOT_RING = np.column_stack((np.cos(np.linspace(0, 2 * math.pi, 15)), np.sin(np.linspace(0, 2 * math.pi, 15))))


class Eye:
  """One eye's outline, as the top and bottom of what shows between the lids at any x"""
  def __init__(self, side: int, p: dict[str, float], blink: float, travel: tuple[float, float], min_height: float = 9.):
    near = 1 + .13 * p['gaze_x'] * side
    self.side = side
    self.near = near
    self.w = EYE_W * p['size'] * near
    self.h = max(min_height, EYE_H * p['size'] * p['open'] * near * (1 - blink))
    self.x = side * EYE_SPACING * p['size'] + p['gaze_x'] * travel[0]
    self.y = p['gaze_y'] * travel[1]
    self.r = min(self.w, self.h) * .46
    self._p = p

  def span(self, x: np.ndarray) -> tuple[np.ndarray, np.ndarray]:
    p, dx = self._p, x - self.x
    corner = np.clip(np.abs(dx) - (self.w / 2 - self.r), 0, self.r)
    half = self.h / 2 - self.r + np.sqrt(np.maximum(0, self.r ** 2 - corner ** 2))
    lid = -self.h / 2 + self.h * (p['lid'] - self.side * dx / self.w * p['tilt'] * .55 + abs(p['tilt']) * .14)
    lower = self.h / 2 - self.h * p['smile'] * (1 - (dx / (self.w * .72)) ** 2 * .9)
    top = np.maximum(-half, lid) if p['lid'] > 1e-3 or abs(p['tilt']) > 1e-3 else -half
    bottom = np.minimum(half, lower) if p['smile'] > 1e-3 else half
    return self.y + top, self.y + np.maximum(top, bottom)

  def outline(self) -> np.ndarray:
    x = self.x + self.w / 2 * _SWEEP
    return _band(x, *self.span(x))

  def contains(self, points: np.ndarray) -> np.ndarray:
    x, y = points[:, 0], points[:, 1]
    top, bottom = self.span(x)
    return (np.abs(x - self.x) <= self.w / 2) & (y >= top) & (y <= bottom) & (bottom > top)

  def disc(self, cx: float, cy: float, r: float) -> np.ndarray | None:
    """A disc, cut off by the lids and the sides of the eye"""
    x = np.clip(cx + r * _SWEEP, self.x - self.w / 2, self.x + self.w / 2)
    half = np.sqrt(np.maximum(0, r ** 2 - (x - cx) ** 2))
    top, bottom = self.span(x)
    top, bottom = np.maximum(top, cy - half), np.minimum(bottom, cy + half)
    if (bottom - top).max() < .5:
      return None
    return _band(x, top, np.maximum(top, bottom))


def _band(x: np.ndarray, top: np.ndarray, bottom: np.ndarray) -> np.ndarray:
  return np.concatenate((np.column_stack((x, top)), np.column_stack((x, bottom))[::-1]))


def _fill_smooth(rect: rl.Rectangle, points: np.ndarray, color: rl.Color) -> None:
  """rl.cpu.polygon has hard edges, which show on big round shapes. Three outlines a third of a pixel apart soften them"""
  tangent = np.roll(points, -1, axis=0) - np.roll(points, 1, axis=0)
  normal = np.column_stack((tangent[:, 1], -tangent[:, 0]))
  normal /= np.maximum(np.hypot(normal[:, 0], normal[:, 1]), 1e-6)[:, None]
  x, y = points[:, 0], points[:, 1]
  if np.dot(x, np.roll(y, -1)) < np.dot(y, np.roll(x, -1)):
    normal = -normal  # outward, whichever way round the points go
  for offset, alpha in ((1 / 3, 1 / 3), (0., 1 / 2), (-1 / 3, 1.)):  # adds up to 1/3, 2/3 and all of the color
    draw_polygon(rect, points + normal * offset, color=rl.Color(color.r, color.g, color.b, round(color.a * alpha)))


def _color(rgb, alpha: float = 1.) -> rl.Color:
  return rl.Color(*(round(float(c)) for c in rgb), round(255 * alpha))


class Evie(Widget):
  def __init__(self):
    super().__init__()
    dt = 1 / gui_app.target_fps
    self._mind = EvieMind()
    self._target = Pose()
    self._pose = {f: float(getattr(self._target, f)) for f in POSE_FIELDS}
    self._pose_time = 0.
    self._color = np.array(GREY, dtype=float)
    self._confidence = FirstOrderFilter(1., .5, dt)
    self._phase = FirstOrderFilter(0., .12, dt)  # 0 road view, 1 eyes, through black
    self._hidden = FirstOrderFilter(0., .05, dt)  # by an alert
    self._small = FirstOrderFilter(0., .1, dt)
    self._pills = FirstOrderFilter(0., .12, dt)
    self._edge_alpha = FirstOrderFilter(0., .1, dt)
    self._edge: tuple[str, int] | None = None
    self._next_blink = 0.
    self._viewer_check_time = float('-inf')
    self._viewer = False
    self._viewer_since: float | None = None
    self._alert = None
    self._font_bold = gui_app.font(FontWeight.BOLD)

  def set_alert(self, alert) -> None:
    self._alert = alert

  def update_phase(self) -> float:
    """Once per frame. 0 is the road view and 1 the eyes, in between the screen dips to black"""
    show = ui_state.evie_mode == EvieMode.ALWAYS or (ui_state.evie_mode == EvieMode.WITH_RIVIEW and self._riview_watching())
    phase = self._phase.update(show)
    if abs(phase - show) < .01:
      phase = self._phase.x = float(show)
    return phase

  def _riview_watching(self) -> bool:
    now = rl.get_time()
    if now - self._viewer_check_time >= VIEWER_CHECK_INTERVAL:
      self._viewer_check_time = now
      self._viewer = viewer_watching(time.monotonic())  # the clock webrtcd uses
      if not self._viewer:
        self._viewer_since = None
      elif self._viewer_since is None:
        self._viewer_since = now
    return self._viewer_since is not None and now - self._viewer_since >= VIEWER_HOLD

  def _read_signals(self) -> Signals:
    sm = ui_state.sm
    if not ui_state.received_since_started('carState'):
      return Signals()
    cs = sm['carState']
    engaged = ui_state.status in (UIStatus.ENGAGED, UIStatus.LAT_ONLY, UIStatus.OVERRIDE)

    yaw_ahead, confidence = 0., 1.
    if ui_state.received_since_started('modelV2') and sm.alive['modelV2']:
      model = sm['modelV2']
      if len(model.orientation.z) > YAW_AHEAD_IDX:
        yaw_ahead = model.orientation.z[YAW_AHEAD_IDX]
      # same as the confidence ball. while the driver overrides, their own input drives the predictions
      predictions = model.meta.disengagePredictions
      if ui_state.status == UIStatus.ENGAGED:
        confidence = (1 - max(predictions.brakeDisengageProbs or [0.])) * (1 - max(predictions.steerOverrideProbs or [0.]))
      elif ui_state.status == UIStatus.LAT_ONLY:
        confidence = 1 - max(predictions.steerOverrideProbs or [0.])

    lead = sm['radarState'].leadOne
    has_lead = sm.valid['radarState'] and lead.present

    push = 0.
    lane_guard = sm['carControlSP'].laneGuard
    if sm.seen['carControlSP'] and lane_guard.enabled and sm['carControl'].latActive:
      brand = ui_state.CP.brand if ui_state.CP is not None else ''
      push = lane_guard_view(lane_guard, cs.vEgo, TUNES.get(brand, STOCK).max_lat_accel).push

    return Signals(engaged=engaged, v_ego=cs.vEgo, a_ego=cs.aEgo, standstill=cs.standstill, yaw_ahead=yaw_ahead,
                   steering_angle=cs.steeringAngleDeg, left_blinker=cs.leftBlinker, right_blinker=cs.rightBlinker,
                   left_blind_spot=cs.leftBlindspot, right_blind_spot=cs.rightBlindspot,
                   lead_distance=lead.dRel if has_lead else None, lead_speed=lead.vLead if has_lead else 0.,
                   confidence=self._confidence.update(confidence), guard_push=push)

  def _update_state(self) -> None:
    now = rl.get_time()
    dt = min(.1, now - self._pose_time)
    if now - self._pose_time > 1.:  # back on screen: start in the pose instead of moving to it
      dt = 10.
    self._pose_time = now

    lateral_mode.update()
    target = self._mind.update(self._read_signals(), now)
    event = self._alert.alert_type.split('/')[0] if self._alert is not None else ''
    if event == 'driverDistracted1':  # a stern look at the driver
      target = replace(target, **STERN)
    self._target = target
    k = 1 - math.exp(-dt / (.045 if target.snap else .16))
    for f in POSE_FIELDS:
      self._pose[f] += (getattr(target, f) - self._pose[f]) * k

    tint = lateral_mode.wheel_tint
    engaged_color = (tint.r, tint.g, tint.b) if tint is not None and lateral_mode.mode == 'torque' else GREEN
    self._color += (np.array({ENGAGED: engaged_color, OFF: GREY, WARN: AMBER}[target.color]) - self._color) * k

    small = event in SMALL_ALERTS
    self._small.update(small)
    self._hidden.update(self._alert is not None and not small)
    self._pills.update(ui_state.evie_speed_pills and self._alert is None)
    if target.edge is not None:
      self._edge = target.edge
    self._edge_alpha.update(target.edge is not None)

  def _blink(self, now: float) -> float:
    since = now - self._next_blink
    if since > .2:
      moving = ui_state.sm['carState'].vEgo > 5.
      self._next_blink = now + (random.uniform(6, 10) if moving else random.uniform(3, 6))
    return .96 * math.sin(since / .2 * math.pi) if 0 < since < .2 and not self._target.snap else 0.

  def _render(self, rect: rl.Rectangle) -> None:
    now = rl.get_time()
    rl.draw_rectangle_rec(rect, rl.BLACK)

    hidden = self._hidden.x
    if hidden < .98:
      self._draw_edge(rect, now)
      self._draw_eyes(rect, self._blink(now))
      self._draw_pills(rect)
    dim = max(hidden, 2 * (1 - self._phase.x))
    if dim > .01:
      rl.draw_rectangle_rec(rect, rl.Color(0, 0, 0, round(255 * min(1., dim))))

  def _draw_eyes(self, rect: rl.Rectangle, blink: float) -> None:
    p = self._pose
    pills, small = self._pills.x, self._small.x
    scale = (1 - PILL_SHRINK * pills) * (1 - .45 * small) * rect.height / H
    angle = math.radians(p['roll'])
    turn = np.array([[math.cos(angle), math.sin(angle)], [-math.sin(angle), math.cos(angle)]]) * scale
    center = np.array([rect.x + rect.width / 2 + PILL_SHIFT * pills, rect.y + rect.height / 2 + 62 * small])

    def fill(points: np.ndarray | None, color: rl.Color) -> None:
      if points is not None:
        _fill_smooth(rect, points @ turn + center, color)

    iris_color = _color(self._color)
    if ui_state.evie_style in (EvieStyle.BRIGHT, EvieStyle.DOTS):
      # no pupils, so the whole eye travels further. less next to the pills, to stay clear of the edge markers
      travel = (46 - 18 * pills, 26)
      for side in (-1, 1):
        if ui_state.evie_style == EvieStyle.BRIGHT:
          fill(Eye(side, p, blink, travel).outline(), iris_color)
        else:
          self._draw_dots(rect, Eye(side, p, blink, travel, min_height=DOT_SPACING + 1), turn, scale, center, iris_color)
      return

    for side in (-1, 1):
      eye = Eye(side, p, blink, (30, 14))
      fill(eye.outline(), SCLERA)
      r = IRIS_R * p['size'] * eye.near
      x, y = eye.x + p['gaze_x'] * 23 - side * 5, eye.y + p['gaze_y'] * 36
      fill(eye.disc(x, y, r), iris_color)
      fill(eye.disc(x, y, r * .68 * p['pupil']), PUPIL)
      fill(eye.disc(x + r * .3, y - r * .36, r * .24), rl.WHITE)
      fill(eye.disc(x - r * .28, y + r * .3, r * .1), rl.WHITE)

  @staticmethod
  def _draw_dots(rect: rl.Rectangle, eye: Eye, turn: np.ndarray, scale: float, center: np.ndarray, color: rl.Color) -> None:
    """The dots stay on their grid, like on a dot matrix, and the eye moves over it"""
    grid = _DOT_GRID[eye.contains(_DOT_GRID @ turn.T / scale)] * scale + center
    if not len(grid):
      return
    # all dots in one polygon: out to each dot and back along the same line, which leaves nothing in between.
    # hundreds of circles would be a slow draw call each
    for grow, alpha in ((1 / 3, .5), (-1 / 3, 1.)):
      rings = grid[:, None] + _DOT_RING * (DOT_R * scale + grow)
      path = np.concatenate((rings, np.broadcast_to(grid[0], (len(grid), 1, 2))), axis=1).reshape(-1, 2)
      draw_polygon(rect, path, color=rl.Color(color.r, color.g, color.b, round(color.a * alpha)))

  def _draw_edge(self, rect: rl.Rectangle, now: float) -> None:
    alpha = self._edge_alpha.x * (1 - self._small.x)
    if self._edge is None or alpha < .02:
      return
    kind, side = self._edge
    left = side < 0
    if kind == BLIND_SPOT:
      width = 74
      solid, clear = _color(AMBER, alpha), _color(AMBER, 0)
      x = rect.x if left else rect.x + rect.width - width
      rl.draw_rectangle_gradient_h(int(x), int(rect.y), width, int(rect.height), solid if left else clear, clear if left else solid)
    elif kind == GUARD:
      x = rect.x + 3 if left else rect.x + rect.width - 11
      rl.draw_rectangle_rounded(rl.Rectangle(x, rect.y + 34, 8, rect.height - 68), 1., 8, _color(AMBER, alpha))
    elif kind == SIGNAL:
      cy = rect.y + rect.height / 2
      tip = np.array([(0, 0), (15, -19), (22, -13), (11, 0), (22, 13), (15, 19)], dtype=float)
      for i in range(2):
        pulse = .45 + .55 * max(0., math.sin(now * 4.2 - i * .9))
        points = tip + (8 + (1 - i) * 18, 0)
        points[:, 0] = rect.x + points[:, 0] if left else rect.x + rect.width - points[:, 0]
        points[:, 1] += cy
        _fill_smooth(rect, points, _color(GREEN, alpha * pulse))

  def _draw_pills(self, rect: rl.Rectangle) -> None:
    alpha = self._pills.x
    if alpha < .02:
      return
    sm = ui_state.sm
    conv = CV.MS_TO_KPH if ui_state.is_metric else CV.MS_TO_MPH

    v_cruise = sm['carState'].vCruiseCluster  # km/h
    max_speed = None
    if sm['selfdriveState'].enabled and 0 < v_cruise < 255:
      max_speed = round(v_cruise * (1 if ui_state.is_metric else CV.KPH_TO_MPH))

    resolver = sm['longitudinalPlanSP'].speedLimit.resolver
    limit = resolver.speedLimit if resolver.speedLimitValid else resolver.speedLimitLast if resolver.speedLimitLastValid else 0.
    limit_speed = round(limit * conv) if limit > 0 else None

    self._draw_pill(rect.x + 16, rect.y + 60, tr("MAX"), max_speed, PILL_BG, PILL_LABEL, rl.WHITE, PILL_DIM, alpha)
    self._draw_pill(rect.x + 16, rect.y + 124, tr("LIMIT"), limit_speed, rl.WHITE, SIGN_TEXT, SIGN_TEXT, SIGN_TEXT, alpha)

  def _draw_pill(self, x: float, y: float, label: str, value: int | None, bg, label_color, value_color, dim_color, alpha: float) -> None:
    def fade(c) -> rl.Color:
      return rl.Color(c.r, c.g, c.b, round(c.a * alpha))

    w, h = 60, 56
    rl.draw_rectangle_rounded(rl.Rectangle(x, y, w, h), .5, 10, fade(bg))
    number = '–' if value is None else str(value)
    for text, size, cy, color in ((label, 15, 15, label_color), (number, 33, 37, value_color if value is not None else dim_color)):
      text_size = measure_text_cached(self._font_bold, text, size)
      rl.draw_text_ex(self._font_bold, text, rl.Vector2(x + (w - text_size.x) / 2, y + cy - text_size.y / 2), size, 0, fade(color))
