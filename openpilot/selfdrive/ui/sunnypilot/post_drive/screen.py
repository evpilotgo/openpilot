"""The screen after a drive: how much of it openpilot drove, a few numbers, and the drive itself drawn as it went.

With enough GPS that is the ribbon along the route, otherwise the skyline of speeds. The comma four has little room, so
it counts the miles while the drive is drawn and then settles on the result, with the other numbers on a second page.
"""
import math
from itertools import pairwise

import numpy as np
import raylib_nb as rl

from openpilot.cereal import log
from openpilot.common.constants import CV
from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.common.swaglog import cloudlog
from openpilot.selfdrive.ui.sunnypilot.post_drive.history import History, Week
from openpilot.selfdrive.ui.sunnypilot.post_drive.recorder import Drive, Mode
from openpilot.selfdrive.ui.sunnypilot.post_drive.scenes import COLORS, Ribbon, Skyline, WeekBars, ease, mix
from openpilot.selfdrive.ui.sunnypilot.post_drive.shapes import disc, line, rounded
from openpilot.selfdrive.ui.sunnypilot.ui_state import ONROAD_BRIGHTNESS_TIMER_PAUSED, OnroadTimerStatus
from openpilot.selfdrive.ui.ui_state import device, ui_state
from openpilot.system.ui.lib.application import FONT_SCALE, FontWeight, MouseEvent, MousePos, gui_app
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.widgets import Widget
from openpilot.system.ui.widgets.button import Button, ButtonStyle
from openpilot.system.ui.widgets.nav_widget import NavWidget

GREY = (180, 180, 180)
LIGHT = (205, 205, 205)
WHITE = (255, 255, 255)
BASELINE = 0.969 / 1.21 * FONT_SCALE  # of the font size, from the top of raylib's text to the baseline
MAX_LABELS = 4


def text(weight: FontWeight, string: str, x: float, baseline: float, size: int, rgb=WHITE, alpha: float = 1.0, align: float = 0.0) -> float:
  """align 0 left, 0.5 center, 1 right of x. Returns the width"""
  font = gui_app.font(weight)
  width = measure_text_cached(font, string, size).x
  if alpha > 0:
    rl.draw_text_ex(font, string, rl.Vector2(x - width * align, baseline - size * BASELINE), size, 0, rl.Color(*rgb, round(255 * min(alpha, 1.0))))
  return width


def fit(weight: FontWeight, string: str, size: int, width: float) -> int:
  """The size at which the text is no wider than that"""
  return min(size, int(size * width / max(measure_text_cached(gui_app.font(weight), string, size).x, 1)))


def distance_text(meters: float) -> tuple[str, str]:
  value, unit = (meters / 1000, tr("km")) if ui_state.is_metric else (meters * CV.METER_TO_MILE, tr("mi"))
  return f"{value:.0f}" if value >= 99.95 else f"{value:.1f}", unit


def duration_text(seconds: float) -> tuple[str, str]:
  minutes = round(seconds / 60)
  return (str(minutes), tr("min")) if minutes < 60 else (f"{minutes // 60}:{minutes % 60:02}", tr("h"))


def percent(part: float, whole: float) -> int:
  """100 only when it was all of it"""
  if whole <= 0 or part <= 0:
    return 0
  value = round(100 * part / whole)
  return min(value, 99) if whole - part > 1.0 else value


def mode_label(mode: Mode | None) -> str:
  return {Mode.ENGAGED: tr("engaged"), Mode.STEERING: tr("steering"), Mode.SPEED: tr("speed control"), None: tr("driven")}[mode]


class WeekView:
  def __init__(self, week: Week):
    self.week = week
    self.bars = WeekBars(week)
    by_mode = week.by_mode
    self.modes = [m for m in WeekBars.ORDER if by_mode[m] > 0]
    self.main = next((m for m in self.modes if m != Mode.YOU), None)
    self.share = percent(by_mode[self.main], week.distance) if self.main is not None else 0
    self.drives = tr("1 drive") if week.drives == 1 else tr("{} drives").format(week.drives)
    names = (tr("mon"), tr("tue"), tr("wed"), tr("thu"), tr("fri"), tr("sat"), tr("sun"))
    self.day_names = [names[d.weekday()] for d in week.days]

  def draw_bars(self, t: float, x0: float, x1: float, base: float, height: float, width: float, size: int) -> None:
    for i, (x, y) in enumerate(self.bars.draw(t, x0, x1, base, height, width, room=size * 1.25)):
      today = i == self.week.today
      baseline = base + size * 1.1
      if today:
        w = measure_text_cached(gui_app.font(FontWeight.BOLD), self.day_names[i], size).x + size * 0.7
        rounded(x - w / 2, baseline - size * 0.91, w, size * 1.14, size, size, WHITE, WHITE)
      text(FontWeight.BOLD if today else FontWeight.MEDIUM, self.day_names[i], x, baseline, size,
           (0, 0, 0) if today else LIGHT if i < self.week.today else (105, 105, 105), align=0.5)
      if (meters := sum(self.week.by_day[i].values())) > 0:
        value = distance_text(meters)[0]
        value = f"{float(value):.0f}" if float(value) >= 10 else value
        text(FontWeight.SEMI_BOLD, value, x, y - size * 0.3, fit(FontWeight.SEMI_BOLD, value, size, width - 4), WHITE, alpha=(t - 0.07 * i) * 2.5, align=0.5)


def open_week(drive: Drive) -> WeekView | None:
  """Saves the drive and looks up its week"""
  try:
    history = History()
    history.save(ui_state.drive_recorder.key, drive, ui_state.drive_recorder.position)
    week = history.week()
    return WeekView(week) if week is not None else None
  except Exception:  # never at the cost of the UI
    cloudlog.exception("post_drive.week_failed")
    return None


class DriveView:
  """What both screens show of a drive"""
  def __init__(self, drive: Drive, bars: int):
    self.drive = drive
    self.ribbon = Ribbon(drive) if drive.route is not None else None
    self.skyline = Skyline(drive, bars) if drive.route is None else None
    self.modes = drive.modes()
    # a drive with only steering is about the steering
    self.main = next((m for m in self.modes if m != Mode.YOU), None)
    self.main_label = mode_label(self.main)

  def stats(self, progress: float) -> dict[str, float]:
    along = self.drive.s if self.ribbon else self.drive.t
    return self.drive.at(min(int(np.searchsorted(along, progress * along[-1])), len(along) - 1))

  def share(self, stats: dict[str, float]) -> int:
    return percent(stats[self.main.name.lower()], stats["distance"]) if self.main is not None else 0

  def last_stat(self, stats: dict[str, float]) -> tuple[str, str, str]:
    """Efficiency when the truck told us, otherwise the distance openpilot drove"""
    if (eff := self.drive.mi_per_kwh) is not None:
      return (f"{eff * CV.MPH_TO_KPH:.1f}", "", tr("km/kWh")) if ui_state.is_metric else (f"{eff:.1f}", "", tr("mi/kWh"))
    return *distance_text(stats[(self.main or Mode.ENGAGED).name.lower()]), self.main_label if self.main is not None else tr("engaged")


def open_view(drive: Drive, bars: int) -> DriveView | None:
  try:
    return DriveView(drive, bars)
  except Exception:  # a drive that can't be drawn isn't worth the UI
    cloudlog.exception("post_drive.view_failed")
    return None


class ParkedScreen:
  """The truck is still on after shifting to Park, so openpilot is still onroad while the screen shows. It makes way for
  the road as soon as the driver leaves Park, and lights a display that is dimmed or off while driving."""
  TIME_ONROAD = 120.0  # s since the last touch, then back to the road view

  def __init__(self):
    self._used_at = 0.0
    self._held_brightness = False

  @staticmethod
  def critical_alert() -> bool:
    return ui_state.started and ui_state.sm["selfdriveState"].alertStatus == log.SelfdriveState.AlertStatus.critical

  def opened(self) -> None:
    self._used_at = rl.get_time()
    self._held_brightness = ui_state.started and ui_state.onroad_brightness_timer != ONROAD_BRIGHTNESS_TIMER_PAUSED
    if self._held_brightness:
      ui_state.reset_onroad_sleep_timer(OnroadTimerStatus.PAUSE)

  def closed(self) -> None:
    if self._held_brightness:
      self._held_brightness = False
      ui_state.reset_onroad_sleep_timer(OnroadTimerStatus.RESUME)

  def is_over(self) -> bool:
    if any(e.left_down for e in gui_app.mouse_events):
      self._used_at = rl.get_time()
    return ui_state.started and (not ui_state.drive_recorder.parked or self.critical_alert() or
                                 rl.get_time() - self._used_at > self.TIME_ONROAD)


class PostDriveMici(NavWidget):
  DRAW_TIME = 3.6
  SETTLE_TIME = 1.4
  START_DELAY = 0.3  # while it slides in
  SWIPE = 40
  BACK_WIDTH = 180  # a tap there goes back
  PEEK_AT, PEEK_TIME, PEEK = DRAW_TIME + 1.8, 0.9, 0.14  # the second page peeks in once, that part of the width

  def __init__(self):
    super().__init__()
    self._view: DriveView | None = None
    self._start: float | None = None
    self._page = 0
    self._page_filter = FirstOrderFilter(0.0, 0.08, 1 / gui_app.target_fps)
    self._press: MousePos | None = None
    self._touched = False
    self._week: WeekView | None = None
    self._week_since: float | None = None  # when it first came up
    self._parked_screen = ParkedScreen()

  def show_event(self):
    super().show_event()
    self._parked_screen.opened()

  def hide_event(self):
    super().hide_event()
    self._parked_screen.closed()

  def show(self, drive: Drive, open_screen: bool = True) -> None:
    """The drive counts for the week either way"""
    week = open_week(drive)
    if not open_screen:
      return
    self._week = week
    self._week_since = None
    self._view = open_view(drive, bars=42)
    if self._view is None:
      return
    self._start = None
    self._page = 0
    self._page_filter.x = 0.0
    self._touched = False
    gui_app.push_widget(self)

  def _handle_mouse_event(self, mouse_event: MouseEvent) -> None:
    super()._handle_mouse_event(mouse_event)
    if mouse_event.left_pressed:
      self._press = mouse_event.pos
      self._touched = True
    elif mouse_event.left_released and self._press is not None:
      dx, dy = mouse_event.pos.x - self._press.x, mouse_event.pos.y - self._press.y
      self._press = None
      if abs(dx) > self.SWIPE and abs(dx) > abs(dy):
        self._page = min(max(self._page + (1 if dx < 0 else -1), 0), self._pages - 1)
      elif abs(dx) < 15 and abs(dy) < 15:
        if self._page > 0 and mouse_event.pos.x < self._rect.x + self.BACK_WIDTH:
          self._page -= 1
        else:
          self._page = (self._page + 1) % self._pages

  @property
  def _pages(self) -> int:
    return 2 if self._week is None else 3

  def _render(self, rect: rl.Rectangle) -> None:
    if self._view is None:
      return
    if self._parked_screen.is_over():
      self.dismiss()
    now = rl.get_time()
    if self._start is None:
      self._start = now + self.START_DELAY
    t = max(now - self._start, 0.0)
    page = self._page_filter.update(self._page)
    if abs(page - self._page) < 0.002:
      page = self._page_filter.x = float(self._page)

    if not self._touched and 0 < (peek := (t - self.PEEK_AT) / self.PEEK_TIME) < 1:
      page = self.PEEK * math.sin(math.pi * peek) ** 2

    if page < 1:
      self._draw_drive(rect.x - page * rect.width, rect.y, t)
    if 0 < page < 2:
      self._draw_stats(rect.x + (1 - page) * rect.width, rect.y, t)
    if page > 1 and self._week is not None:
      if self._week_since is None:
        self._week_since = now
      self._draw_week(self._week, rect.x + (2 - page) * rect.width, rect.y, now - self._week_since, t)
    self._draw_page_dots(rect.x + rect.width / 2 - 16, rect.y + 222, page, self._pages)

  @staticmethod
  def _draw_page_dots(x: float, y: float, page: float, pages: int) -> None:
    """The page that shows is a long one"""
    x -= 15 + 8 * (pages - 2)
    for i in range(pages):
      on = max(0.0, 1 - abs(page - i))
      w = 14 * on
      line(np.array([[x, y], [x + w + 0.01, y]]), 8, np.array([WHITE]), 0.4 + 0.6 * on)
      disc(x, y, 4, WHITE, 0.4 + 0.6 * on)
      disc(x + w, y, 4, WHITE, 0.4 + 0.6 * on)
      x += w + 16

  @staticmethod
  def _draw_page_button(x: float, y: float, string: str, forward: bool, t: float, alpha: float) -> None:
    """Says where the other page is, with an arrow that keeps moving that way. x is the outer edge"""
    width = measure_text_cached(gui_app.font(FontWeight.MEDIUM), string, 26).x + 46
    left = x - width if forward else x
    rl.draw_rectangle_rounded(rl.Rectangle(left, y, width, 32), 1.0, 12, rl.Color(58, 58, 58, round(255 * alpha)))
    text(FontWeight.MEDIUM, string, left + (14 if forward else 32), y + 24, 26, alpha=alpha)
    way = 1 if forward else -1
    tip = (x - 13 if forward else x + 13) + way * 3 * max(0.0, math.sin(t * 4.5))
    line(np.array([[tip - way * 7, y + 9], [tip, y + 16], [tip - way * 7, y + 23]]), 3, np.array([WHITE, WHITE]), alpha)

  def _draw_drive(self, x: float, y: float, t: float) -> None:
    view = self._view
    progress = ease(t / self.DRAW_TIME)
    stats = view.stats(progress)
    miles, unit = distance_text(stats["distance"])
    settled = min(max((t - self.DRAW_TIME - 0.45) / 0.45, 0.0), 1.0)

    if view.skyline is not None:
      view.skyline.draw(progress, x + 16, x + 520, y + 202, 76, 0.58)
      value, labels = (miles, (f"{unit} {view.main_label}", " ".join(duration_text(stats["duration"])))) if view.main is None else \
                      (f"{view.share(stats)}%", (view.main_label, f"{miles} {unit}"))
      left = x + 28 + text(FontWeight.BOLD, value, x + 16, y + 68, 74)
      right = text(FontWeight.BOLD, tr("Nice drive!"), x + 520, y + 39, 32, align=1)
      text(FontWeight.NORMAL, tr("today's trip"), x + 520, y + 68, 26, GREY, align=1)
      room = x + 520 - right - 12 - left
      text(FontWeight.MEDIUM, labels[0], left, y + 39, fit(FontWeight.MEDIUM, labels[0], 34, room))
      text(FontWeight.MEDIUM, labels[1], left, y + 68, 28, GREY)
    else:
      settle = ease((t - self.DRAW_TIME + 0.5) / self.SETTLE_TIME)
      view.ribbon.draw(t, progress, mix((x + 12, y + 80, 512, 124), (x + 254, y + 78, 274, 120), settle), 3)
      text(FontWeight.BOLD, tr("Nice drive!"), x + 520, y + 42, 38, align=1)
      text(FontWeight.NORMAL, tr("today's trip"), x + 520, y + 72, 28, GREY, align=1)

      counting = 1 - min(max((t - self.DRAW_TIME) / 0.25, 0.0), 1.0)
      w = text(FontWeight.BOLD, miles, x + 16, y + 68, 74, alpha=counting)
      text(FontWeight.MEDIUM, unit, x + 26 + w, y + 68, 36, alpha=counting)
      if settled > 0:
        up = (1 - ease(settled)) * 12
        total = " ".join(duration_text(stats["duration"]))
        if view.main is None:
          text(FontWeight.BOLD, miles, x + 12, y + 92 + up, 96, alpha=settled)
          text(FontWeight.MEDIUM, f"{unit} {view.main_label}", x + 16, y + 136 + up, 38, alpha=settled)
        else:
          text(FontWeight.BOLD, f"{view.share(stats)}%", x + 12, y + 92 + up, 104 if view.share(stats) < 100 else 88, alpha=settled)
          text(FontWeight.MEDIUM, view.main_label, x + 16, y + 136 + up, 38, alpha=settled)
          total = f"{miles} {unit}, {total}"
        text(FontWeight.NORMAL, total, x + 16, y + 186, 32, GREY, alpha=settled)
    if settled > 0:
      self._draw_page_button(x + 524, y + 206, tr("more stats"), True, t, settled)

  def _draw_stats(self, x: float, y: float, t: float) -> None:
    stats = self._view.drive.at_end
    cells = ((*duration_text(stats["duration"]), tr("drive time")), (str(stats["takeovers"]), "", tr("takeovers")),
             (*distance_text(stats["longest"]), tr("longest stretch")), self._view.last_stat(stats))
    for i, (value, unit, label) in enumerate(cells):
      cx, cy = x + 16 + 260 * (i % 2), y + 100 * (i // 2)
      w = text(FontWeight.BOLD, value, cx, cy + 53, 54)
      text(FontWeight.MEDIUM, unit, cx + w + 8, cy + 53, 32)
      text(FontWeight.NORMAL, label, cx, cy + 85, 30, GREY)
    self._draw_page_button(x + 12, y + 206, tr("back"), False, t, 1.0)
    if self._week is not None:
      self._draw_page_button(x + 524, y + 206, tr("this week"), True, t, 1.0)

  def _draw_week(self, view: WeekView, x: float, y: float, since: float, t: float) -> None:
    miles, unit = distance_text(view.week.distance)
    value, labels = (miles, (f"{unit} {mode_label(None)}", " ".join(duration_text(view.week.duration)))) if view.main is None else \
                    (f"{view.share}%", (mode_label(view.main), f"{miles} {unit}"))
    left = x + 28 + text(FontWeight.BOLD, value, x + 16, y + 68, 74)
    right = text(FontWeight.BOLD, tr("this week"), x + 520, y + 39, 32, align=1)
    text(FontWeight.NORMAL, view.drives, x + 520, y + 68, 26, GREY, align=1)
    text(FontWeight.MEDIUM, labels[0], left, y + 39, fit(FontWeight.MEDIUM, labels[0], 34, x + 520 - right - 12 - left))
    text(FontWeight.MEDIUM, labels[1], left, y + 68, 28, GREY)
    view.draw_bars(since, x + 9, x + 527, y + 169, 89, 62, 24)
    self._draw_page_button(x + 12, y + 206, tr("back"), False, t, 1.0)


class PostDriveBig(Widget):
  DRAW_TIME = 5.0
  MARGIN = 60

  def __init__(self):
    super().__init__()
    self._view: DriveView | None = None
    self._start: float | None = None
    self._done = Button(tr("Done"), self._close, font_size=48, button_style=ButtonStyle.NORMAL)
    self._week: WeekView | None = None
    self._week_since: float | None = None  # while it shows
    self._week_button = Button(tr("This week"), self._toggle_week, font_size=48, button_style=ButtonStyle.NORMAL)
    device.add_interactive_timeout_callback(self._on_interactive_timeout)
    self._parked_screen = ParkedScreen()

  def show_event(self):
    super().show_event()
    self._parked_screen.opened()

  def hide_event(self):
    super().hide_event()
    self._parked_screen.closed()

  def _on_interactive_timeout(self) -> None:
    # onroad that is after 10 s, and the display stays on
    if not ui_state.started:
      self._close()

  def show(self, drive: Drive, open_screen: bool = True) -> None:
    """The drive counts for the week either way"""
    week = open_week(drive)
    if not open_screen:
      return
    self._week = week
    self._week_since = None
    self._week_button.set_text(tr("This week"))
    self._view = open_view(drive, bars=110)
    if self._view is None:
      return
    self._start = None
    gui_app.push_widget(self)

  def _toggle_week(self) -> None:
    self._week_since = rl.get_time() if self._week_since is None else None
    self._week_button.set_text(tr("This week") if self._week_since is None else tr("This drive"))

  def _draw_buttons(self, y: float) -> None:
    self._done.render(rl.Rectangle(2160 - self.MARGIN - 260, y, 260, 112))
    if self._week is not None:
      self._week_button.render(rl.Rectangle(2160 - self.MARGIN - 260 - 24 - 300, y, 300, 112))

  def _close(self) -> None:
    if gui_app.get_active_widget() is self:
      gui_app.pop_widget()

  def _render(self, rect: rl.Rectangle) -> None:
    if self._parked_screen.is_over():
      self._close()
      return
    if self._view is None:
      return
    now = rl.get_time()
    if self._start is None:
      self._start = now
    t = now - self._start
    progress = ease(t / self.DRAW_TIME)
    stats = self._view.stats(progress)
    rl.draw_rectangle_rec(rect, rl.BLACK)
    if self._week is not None and self._week_since is not None:
      self._draw_week(self._week, now - self._week_since)
    elif self._view.ribbon is not None:
      self._view.ribbon.draw(t, progress, (80, 330, 1700, 510), 8)
      self._draw_headline(stats, beside=False)
      text(FontWeight.BOLD, tr("Nice drive!"), 800, 152, 92)
      text(FontWeight.NORMAL, tr("Today's trip"), 804, 222, 52, GREY)
      self._draw_legend(self._view.modes, vertical=True)
      self._draw_stats(stats, y=952, x0=self.MARGIN, x1=2160 - self.MARGIN)
      self._draw_buttons(56)
    else:
      spots = self._view.skyline.draw(progress, self.MARGIN, 2160 - self.MARGIN, 892, 325, 1.9)
      if len(spots) <= MAX_LABELS and all(b[0] - a[0] > 230 for a, b in pairwise(spots)):
        for x, y in spots:
          rl.draw_line_ex(rl.Vector2(x, 420), rl.Vector2(x, y), 4, rl.WHITE)
          text(FontWeight.MEDIUM, tr("Takeover"), min(max(x, 160), 2000), 406, 40, align=0.5)
      self._draw_headline(stats, beside=True, down=88)
      w = text(FontWeight.BOLD, tr("Nice drive!"), self.MARGIN, 92, 72)
      text(FontWeight.NORMAL, tr("Today's trip"), self.MARGIN + w + 32, 92, 52, GREY)
      self._draw_legend(self._view.modes, vertical=False)
      self._draw_stats(stats, y=236, x0=1070, x1=2160 - self.MARGIN)
      self._draw_buttons(940)

  def _draw_week(self, view: WeekView, since: float) -> None:
    week = view.week
    w = text(FontWeight.BOLD, tr("This week"), self.MARGIN, 92, 72)
    text(FontWeight.NORMAL, view.drives, self.MARGIN + w + 32, 92, 52, GREY)
    total, unit = distance_text(week.distance)
    if view.main is None:
      w = text(FontWeight.BOLD, total, 52, 324, 236)
      lines = [f"{unit} {mode_label(None)}"]
    else:
      w = text(FontWeight.BOLD, f"{view.share}%", 52, 324, 236)
      lines = [mode_label(view.main), tr("{} of {}").format(distance_text(week.by_mode[view.main])[0], f"{total} {unit}")]
    for i, string in enumerate(lines):
      text(FontWeight.MEDIUM, string, 52 + w + 36, 324 - 65 * (len(lines) - 1 - i), 52)
    cells = [(*duration_text(week.duration), tr("Drive time")), (str(week.takeovers), "", tr("Takeovers")),
             (*distance_text(week.longest), tr("Longest stretch"))]
    self._draw_cells(cells, cells, 236, 1130, 2160 - self.MARGIN)
    view.draw_bars(since, self.MARGIN - 24, 2160 - self.MARGIN + 24, 850, 440, 244, 48)
    self._draw_legend(view.modes, vertical=False, speed=False)
    self._draw_buttons(940)

  def _draw_headline(self, stats: dict[str, float], beside: bool, down: int = 0) -> None:
    view = self._view
    total, unit = distance_text(stats["distance"])
    if view.main is None:
      w = text(FontWeight.BOLD, total, 52, 236 + down, 236)
      lines = [f"{unit} {view.main_label}"]
    else:
      w = text(FontWeight.BOLD, f"{view.share(stats)}%", 52, 236 + down, 236)
      part = tr("{} of {}").format(distance_text(stats[view.main.name.lower()])[0], f"{total} {unit}")
      lines = [view.main_label, part] if beside else [f"{view.main_label}, {part}"]
    for i, string in enumerate(lines):
      if beside:
        text(FontWeight.MEDIUM, string, 52 + w + 36, 236 + down - 65 * (len(lines) - 1 - i), 52)
      else:
        text(FontWeight.MEDIUM, string, self.MARGIN, 318, 52)

  def _draw_legend(self, modes: list[Mode], vertical: bool, speed: bool = True) -> None:
    labels = {Mode.ENGAGED: tr("Engaged"), Mode.STEERING: tr("Steering"), Mode.SPEED: tr("Speed"), Mode.YOU: tr("You")}
    x, y = (1822, 258) if vertical else (self.MARGIN, 1012)
    for mode in modes:
      disc(x + 13, y - 14, 13, COLORS[mode])
      w = text(FontWeight.NORMAL, labels[mode], x + 40, y, 40, LIGHT)
      x, y = (x, y + 62) if vertical else (x + w + 110, y)
    if speed:
      text(FontWeight.NORMAL, tr("Taller is faster"), x, y, 40, LIGHT)

  def _draw_stats(self, stats: dict[str, float], y: float, x0: float, x1: float) -> None:
    cells = [(*duration_text(stats["duration"]), tr("Drive time")), (str(stats["takeovers"]), "", tr("Takeovers")),
             (*distance_text(stats["longest"]), tr("Longest stretch"))]
    if self._view.drive.mi_per_kwh is not None:
      cells.append(self._view.last_stat(stats))
    final = self._view.drive.at_end
    widest = [duration_text(final["duration"]), (str(final["takeovers"]), ""), distance_text(final["longest"])] + [c[:2] for c in cells[3:]]
    self._draw_cells(cells, widest, y, x0, x1)

  @staticmethod
  def _draw_cells(cells: list[tuple[str, str, str]], widest: list[tuple], y: float, x0: float, x1: float) -> None:
    """widest has the values and units to make room for, so nothing moves while the numbers count"""
    semi_bold = gui_app.font(FontWeight.SEMI_BOLD)
    widths = [max(measure_text_cached(semi_bold, w[0], 84).x + measure_text_cached(semi_bold, w[1], 48).x + 16,
                  measure_text_cached(gui_app.font(FontWeight.NORMAL), c[2], 42).x) for w, c in zip(widest, cells, strict=True)]
    gap = (x1 - x0 - sum(widths)) / (len(cells) - 1)
    x = x0
    for (value, unit, label), width in zip(cells, widths, strict=True):
      w = text(FontWeight.SEMI_BOLD, value, x, y, 84)
      text(FontWeight.SEMI_BOLD, unit, x + w + 16, y, 48)
      text(FontWeight.NORMAL, label, x, y + 62, 42, GREY)
      x += width + gap
