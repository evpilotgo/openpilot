"""The two pictures of a drive: a ribbon in 3D along the route, as high as the truck was fast, and for drives without
enough GPS the same speeds as a row of bars that a truck drives past."""
import math

import numpy as np

from openpilot.common.constants import CV
from openpilot.selfdrive.ui.sunnypilot.post_drive.history import Week
from openpilot.selfdrive.ui.sunnypilot.post_drive.recorder import Drive, Mode
from openpilot.selfdrive.ui.sunnypilot.post_drive.shapes import disc, line, pack, polygon, quads, rounded, segments, triangles

COLORS = {Mode.YOU: (160, 160, 160), Mode.ENGAGED: (0, 255, 64), Mode.STEERING: (61, 139, 255), Mode.SPEED: (176, 108, 255)}
COLOR_LIST = np.array([COLORS[m] for m in Mode])
WHITE = (255, 255, 255)
FULL_HEIGHT_MIN = 35 * CV.MPH_TO_MS  # a drive slower than this doesn't reach the full height

Rect = tuple[float, float, float, float]  # x, y, w, h


def ease(v: float) -> float:
  v = min(max(v, 0.0), 1.0)
  return 4 * v ** 3 if v < 0.5 else 1 - (2 - 2 * v) ** 3 / 2


def mix(a: Rect, b: Rect, f: float) -> Rect:
  return tuple(x + (y - x) * f for x, y in zip(a, b, strict=True))


class Ribbon:
  POINTS = 240
  HEIGHT = 0.15  # of the route's length on screen
  PITCH = 0.5
  DISTANCE = 2.0  # of the camera, in the same unit
  DRIFT = 0.045  # rad/s while it's being drawn
  TURN_TIME = 8.0  # s for a full turn, afterwards
  TURN_START = 1.2  # s to get up to that speed
  RISE = 0.06  # part of the route that is still rising behind the truck

  def __init__(self, drive: Drive):
    assert drive.route is not None
    s = drive.s[drive.route_start:]
    self._s0, self._length = s[0], s[-1] - s[0]

    edges = np.linspace(s[0], s[-1], self.POINTS + 1)
    middle = (edges[1:] + edges[:-1]) / 2
    steady = drive.s + np.arange(len(drive.s)) * 1e-6  # standing still, for interp
    speed = np.diff(edges) / np.maximum(np.diff(np.interp(edges, steady, drive.t)), 1e-3)  # the average, so stops make a notch
    at = np.concatenate((edges[:1], middle, edges[-1:]))
    self._part = (at - s[0]) / self._length
    self._height = np.concatenate(([0.0], speed, [0.0])) / max(speed.max(), FULL_HEIGHT_MIN)
    self._rgb = COLOR_LIST[drive.mode[np.clip(np.searchsorted(drive.s, at[1:]), 0, len(drive.s) - 1)]]
    self._takeovers = (drive.s[drive.takeovers[drive.takeovers >= max(drive.route_start, 1)] - 1] - s[0]) / self._length

    # lying across the screen, whichever way the drive went, with the start on the left
    xy = np.column_stack([np.interp(at, s + np.arange(len(s)) * 1e-6, drive.route[:, i]) for i in range(2)])
    xy -= xy.mean(axis=0)
    axis = np.linalg.eigh(np.cov(xy.T))[1][:, 1]
    if np.dot(xy[-1] - xy[0], axis) < 0:
      axis = -axis
    xy = xy @ np.array([[axis[0], -axis[1]], [axis[1], axis[0]]])
    xy -= (xy.max(axis=0) + xy.min(axis=0)) / 2
    self._xy = xy / max(np.ptp(xy, axis=0).max(), 1e-6)

    # sized for how it lies while it's drawn, and it keeps that size: turned, it may reach past its place
    both, height = np.concatenate((self._xy, self._xy)), np.concatenate((np.zeros(len(at)), self._height * self.HEIGHT))
    seen = np.concatenate([self._view(both, height, yaw) for yaw in (0.0, self.DRIFT * 3, self.DRIFT * 6)])
    self._low, self._high = seen.min(axis=0), seen.max(axis=0)

    # round, so that it looks the same from everywhere and never gets behind the camera
    reach, step = 1.5, 0.13
    n = np.arange(-11, 12) * step
    far = np.sqrt(reach ** 2 - n ** 2)
    self._grid = np.concatenate((np.stack((np.column_stack((n, -far)), np.column_stack((n, far))), axis=1),
                                 np.stack((np.column_stack((-far, n)), np.column_stack((far, n))), axis=1)))

  @classmethod
  def yaw(cls, t: float, turn_from: float) -> float:
    """Drifts a little while the route is drawn, then keeps turning"""
    turning = max(t - turn_from, 0.0)
    if turning < cls.TURN_START:
      turned = turning ** 2 / (2 * cls.TURN_START)
    else:
      turned = turning - cls.TURN_START / 2
    return cls.DRIFT * t + (2 * math.pi / cls.TURN_TIME - cls.DRIFT) * turned

  def _view(self, xy: np.ndarray, height: np.ndarray, yaw: float) -> np.ndarray:
    across = xy[:, 0] * math.cos(yaw) - xy[:, 1] * math.sin(yaw)
    away = xy[:, 0] * math.sin(yaw) + xy[:, 1] * math.cos(yaw)
    cp, sp = math.cos(self.PITCH), math.sin(self.PITCH)
    scale = self.DISTANCE / (self.DISTANCE + away * cp - height * sp)
    return np.column_stack((across * scale, -(away * sp + height * cp) * scale))

  def draw(self, t: float, turn_from: float, progress: float, rect: Rect, width: float) -> None:
    """progress 0 to 1 of the drive's distance, rect is what the ribbon fills while it's drawn. It turns from turn_from on"""
    x, y, w, h = rect
    yaw = self.yaw(t, turn_from)
    size = self._high - self._low
    k = min(w / size[0], h / size[1])
    center = np.array([x + w / 2, y + h / 2]) - (self._high + self._low) / 2 * k

    def screen(xy, height):
      return center + self._view(xy, height, yaw) * k

    grid = screen(self._grid.reshape(-1, 2), np.zeros(len(self._grid) * 2)).reshape(-1, 2, 2)
    segments(grid[:, 0], grid[:, 1], max(width * 0.35, 1.0), (30, 30, 30))

    ground = np.zeros(len(self._xy))
    floor = screen(self._xy, ground)
    line(floor, width * 0.7, np.tile((56, 56, 56), (len(floor) - 1, 1)))

    done = (progress * (self._s0 + self._length) - self._s0) / self._length
    if done <= 0:
      return
    n = max(int(np.searchsorted(self._part, done, side="right")), 1)  # points passed
    head = np.array([np.interp(done, self._part, self._xy[:, i]) for i in range(2)])
    xy, part = self._xy[:n], self._part[:n]
    rise = np.clip((done - part) / self.RISE, 0.0, 1.0) if progress < 1 else np.ones(n)
    height = self._height[:n] * self.HEIGHT * (1 - (1 - rise) ** 3)
    if done < 1:
      xy, height = np.concatenate((xy, head[None])), np.concatenate((height, [0.0]))
    low, top = screen(xy, np.zeros(len(xy))), screen(xy, height)
    rgb = self._rgb[:len(xy) - 1]
    quads(low[:-1], low[1:], top[1:], top[:-1], pack(rgb, 0.10), pack(rgb, 0.55))
    line(top, width, rgb)

    for at in self._takeovers[self._takeovers < done]:
      spot = np.array([[np.interp(at, self._part, self._xy[:, i]) for i in range(2)]])
      up = screen(spot, np.array([np.interp(at, part, height[:n])]))[0]
      disc(up[0], up[1] - width * 3.5, width * 1.7, WHITE)
    if done < 1:
      truck = screen(head[None], np.zeros(1))[0]
      disc(truck[0], truck[1], width * 5, WHITE, 0.25)
      disc(truck[0], truck[1], width * 2.2, WHITE)


# a pickup from the side, 108 long, wheels on y = 0, in convex parts
TRUCK_BODY = np.array([(-54, -10), (-54, -31), (31, -33), (50, -30), (53, -28), (54, -25), (54, -10)], dtype=float)
TRUCK_CAB = np.array([(-15, -30), (-10, -49), (-9, -50.5), (-6, -51), (16, -51), (19, -50.5), (21, -48), (32, -32)], dtype=float)
TRUCK_WINDOWS = (np.array([(-5, -46), (3, -46), (3, -34), (-8, -34)], dtype=float),
                 np.array([(7, -46), (15, -46), (23, -34), (7, -34)], dtype=float))
TRUCK_BEAM = np.array([(52, -26), (170, -42), (170, -2), (52, -19)], dtype=float)


def draw_truck(x: float, y: float, scale: float, lights: bool) -> None:
  at = np.array([x, y])
  if lights:
    a, b, c, d = (at + TRUCK_BEAM * scale)[:, None]
    quads(a, d, c, b, pack([WHITE], 0.5), pack([WHITE], 0.0))
  for shape, color in ((TRUCK_BODY, WHITE), (TRUCK_CAB, WHITE), (TRUCK_WINDOWS[0], (0, 0, 0)), (TRUCK_WINDOWS[1], (0, 0, 0))):
    polygon(at + shape * scale, color)
  for wheel in (-33, 33):
    for r, color in ((13, (0, 0, 0)), (9, (208, 208, 208)), (4, (0, 0, 0))):
      disc(x + wheel * scale, y - 9 * scale, r * scale, color)


CAP = np.linspace(math.pi, 2 * math.pi, 9)


def bars(x: np.ndarray, top: np.ndarray, w: float, h: np.ndarray, rgb: np.ndarray) -> None:
  """Bars with a round top, all at once"""
  r = np.minimum(w / 2, h)
  full, clear = pack(rgb, 1.0), pack(rgb, 0.0)
  left, right, low = x, x + w, top + h
  quads(np.column_stack((left, top + r)), np.column_stack((right, top + r)), np.column_stack((right, low)), np.column_stack((left, low)), full, full)
  arc = np.column_stack((np.cos(CAP), np.sin(CAP)))
  center = np.column_stack((x + w / 2, top + r))
  size = np.column_stack((np.full(len(x), w / 2), r))
  ring = center[:, None] + arc[None] * size[:, None]  # (bar, point, 2)
  outer = ring + arc[None] * 0.7
  parts = len(CAP) - 1
  fan = np.stack((np.repeat(center[:, None], parts, axis=1), ring[:, :-1], ring[:, 1:]), axis=2)
  triangles(fan.reshape(-1, 2), np.repeat(full, parts * 3))
  quads(ring[:, :-1].reshape(-1, 2), ring[:, 1:].reshape(-1, 2), outer[:, 1:].reshape(-1, 2), outer[:, :-1].reshape(-1, 2),
        np.repeat(full, parts), np.repeat(clear, parts))


class Skyline:
  def __init__(self, drive: Drive, bars: int):
    n = max(min(bars, len(drive.t) - 1), 1)
    edges = np.linspace(0, drive.t[-1], n + 1)
    self._at = (edges[1:] + edges[:-1]) / 2 / drive.t[-1]
    speed = np.diff(np.interp(edges, drive.t, drive.s)) / np.diff(edges)
    self._height = speed / max(speed.max(), FULL_HEIGHT_MIN)
    self._mode = drive.mode[np.clip(np.searchsorted(drive.t, self._at * drive.t[-1]), 0, len(drive.t) - 1)]
    self._takeovers = np.unique(np.minimum((drive.t[np.maximum(drive.takeovers - 1, 0)] / drive.t[-1] * n).astype(int), n - 1)) \
      if len(drive.takeovers) else np.empty(0, int)
    self._mode[self._takeovers] = Mode.YOU  # it may have been shorter than a bar
    self._rgb = COLOR_LIST[self._mode]

  def draw(self, progress: float, x0: float, x1: float, road_y: float, height: float, scale: float) -> list[tuple[float, float]]:
    """progress 0 to 1 of the drive's time, height is that of the bars. Returns where the takeovers passed so far are"""
    n = len(self._at)
    step = (x1 - x0) / n
    base = road_y - 59 * scale
    x = x0 + step * np.arange(n) + step * 0.14
    w = min(step * 0.72, 40 * scale)
    x += (step * 0.72 - w) / 2

    a = np.clip((progress - self._at) * 14, 0.0, 1.0) if progress < 1 else np.ones(n)
    grow = 1 - (1 - a) ** 3 * np.cos(a * 5)  # overshoots a little
    passed = a > 0
    h = np.where(passed, np.maximum(self._height * height * grow, 4 * scale), 3 * scale)
    bars(x, base - h, w, h, np.where(passed[:, None], self._rgb, 32))

    line(np.array([[0.0, road_y + 2 * scale], [x0 + x1, road_y + 2 * scale]]), max(2 * scale, 2.0), np.array([[74, 74, 74]]))
    shown = []
    for i in self._takeovers[passed[self._takeovers]]:
      cx = x[i] + w / 2
      disc(cx, base - h[i] - 10 * scale, 5 * scale, WHITE, float(a[i]))
      shown.append((float(cx), float(base - h[i] - 10 * scale)))
    half = 54 * scale
    draw_truck(x0 + half + (x1 - x0 - 2 * half) * progress, road_y, scale, progress < 1)
    return shown


class WeekBars:
  """A slot for each day that fills up with the miles, by who drove"""
  ORDER = (Mode.ENGAGED, Mode.STEERING, Mode.SPEED, Mode.YOU)  # from the bottom
  SLOT, SLOT_TODAY, SLOT_AHEAD = (30, 30, 30), (52, 52, 52), (17, 17, 17)
  DARKEST = 0.38  # at the bottom, as the ribbon

  def __init__(self, week: Week):
    self._today = week.today
    self._parts = np.array([[day[m] for m in self.ORDER] for day in week.by_day])
    self._parts /= max(self._parts.sum(axis=1).max(), 1.0)

  def draw(self, t: float, x0: float, x1: float, base: float, height: float, width: float, room: float) -> list[tuple[float, float]]:
    """t since it came up, room is what stays free above the highest bar. Returns the middle and top of each bar"""
    step = (x1 - x0) / len(self._parts)
    radius, gap = width * 0.17, max(width * 0.03, 1.0)
    tops = []
    for i, parts in enumerate(self._parts):
      x = x0 + step * i + (step - width) / 2
      slot = self.SLOT_TODAY if i == self._today else self.SLOT if i < self._today else self.SLOT_AHEAD
      rounded(x, base - height, width, height, radius, radius, slot, slot)

      grow = 1 - (1 - min(max((t - 0.07 * i) / 0.7, 0.0), 1.0)) ** 3
      shown = [(m, part) for m, part in zip(self.ORDER, parts, strict=True) if part > 0]
      total = parts.sum() * (height - room) * grow
      y = float(base)
      for j, (m, part) in enumerate(shown):
        h = part * (height - room) * grow
        last = j == len(shown) - 1
        shade = [self.DARKEST + (1 - self.DARKEST) * min((base - at) / max(total, 1.0), 1.0) for at in (y - h, y)]
        color = np.array(COLORS[m])
        rounded(x, y - h, width, h - gap if j > 0 and h > 5 * gap else h, radius if last else 0, radius if j == 0 else 0, color * shade[0], color * shade[1])
        y -= h
      tops.append((x + width / 2, y))
    return tops
