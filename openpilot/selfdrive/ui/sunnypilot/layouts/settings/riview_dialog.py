import time

import raylib_nb as rl

from openpilot.common.qrcode import make_texture
from openpilot.common.swaglog import cloudlog
from openpilot.system.ui.lib.application import FontWeight, gui_app
from openpilot.system.ui.lib.multilang import tr
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.lib.wrap_text import wrap_text
from openpilot.system.ui.widgets import Widget
from openpilot.system.ui.widgets.button import Button, ButtonStyle, IconButton
from openpilot.system.webrtc.opview_web import Installer, app_url, installed_version


class RiViewDialog(Widget):
  """RiView on a phone: steps and the download on the left, a QR code of the app's address on this comma on the right.
  Laid out as the pairing dialog."""

  CHECK_INTERVAL = 2  # seconds: the comma's address (it changes with the network) and the downloaded app's version

  def __init__(self):
    super().__init__()
    self._installer = Installer()
    self._url: str | None = None
    self._version: str | None = None
    self._qr_texture: rl.Texture | None = None
    self._last_check = float('-inf')
    self._close_btn = IconButton(gui_app.texture("icons/close.png", 80, 80))
    self._close_btn.set_click_callback(gui_app.pop_widget)
    self._download_btn = Button(self._button_text, self._installer.start, font_size=55, button_style=ButtonStyle.PRIMARY)
    self._download_btn.set_enabled(lambda: not self._installer.busy)

  def _button_text(self) -> str:
    if self._installer.busy:
      return tr("Downloading...")
    return tr("Download RiView") if self._version is None else tr("Update RiView")

  def _check(self) -> None:
    now = time.monotonic()
    if now - self._last_check < self.CHECK_INTERVAL:
      return
    self._last_check = now
    self._version = installed_version()
    url = app_url()
    if url != self._url:
      self._url = url
      if self._qr_texture and self._qr_texture.id != 0:
        rl.unload_texture(self._qr_texture)
      self._qr_texture = None
      if url:
        try:
          self._qr_texture = make_texture(url)
        except Exception:
          cloudlog.exception("RiView QR code generation failed")

  def _render(self, rect: rl.Rectangle) -> int:
    rl.clear_background(rl.Color(224, 224, 224, 255))
    self._check()

    margin = 70
    content = rl.Rectangle(rect.x + margin, rect.y + margin, rect.width - 2 * margin, rect.height - 2 * margin)
    y = content.y

    close_size, pad = 80, 20
    self._close_btn.render(rl.Rectangle(content.x - pad, y - pad, close_size + pad * 2, close_size + pad * 2))
    y += close_size + 40

    left_width = int(content.width * 0.5 - 15)
    title_font = gui_app.font(FontWeight.NORMAL)
    title = wrap_text(title_font, tr("Open RiView on your phone"), 75, left_width)
    rl.draw_text_ex(title_font, "\n".join(title), rl.Vector2(content.x, y), 75, 0.0, rl.BLACK)
    y += len(title) * 75 + 50

    y = self._render_steps(rl.Rectangle(content.x, y, left_width, content.height))

    # the downloaded app's version, or how the download went, then the button
    status = self._installer.status or (tr("RiView isn't downloaded yet") if self._version is None else
                                        tr("RiView {} is on this comma").format(self._version) if self._version else tr("RiView is on this comma"))
    status_font = gui_app.font(FontWeight.NORMAL)
    status_lines = wrap_text(status_font, status, 40, left_width)
    rl.draw_text_ex(status_font, "\n".join(status_lines), rl.Vector2(content.x, y + 10), 40, 0.0, rl.Color(70, 70, 70, 255))
    button_y = max(y + 10 + len(status_lines) * 40 + 30, content.y + content.height - 140)
    self._download_btn.render(rl.Rectangle(content.x, button_y, left_width, 140))

    right_width = content.width // 2 - 20
    qr_size = min(right_width, content.height - 80) - 40  # room for the address under it
    qr_rect = rl.Rectangle(content.x + left_width + 40 + (right_width - qr_size) // 2, content.y, qr_size, qr_size)
    self._render_qr(qr_rect)
    return -1

  def _render_steps(self, rect: rl.Rectangle) -> float:
    steps = [
      tr("Put your phone on the same Wi-Fi or hotspot as this comma"),
      tr("Scan the code and install the certificate it offers"),
      tr("Install it, trust it in About > Certificate Trust Settings, then open RiView and Add to Home Screen"),
    ]
    font = gui_app.font(FontWeight.BOLD)
    y = rect.y
    for i, text in enumerate(steps):
      radius = 25
      circle_x = rect.x + radius + 15
      text_x = rect.x + radius * 2 + 40
      wrapped = wrap_text(font, text, 47, int(rect.width - (radius * 2 + 40)))
      text_height = len(wrapped) * 47
      circle_y = y + text_height // 2
      rl.draw_circle(int(circle_x), int(circle_y), radius, rl.Color(70, 70, 70, 255))
      number = str(i + 1)
      size = measure_text_cached(font, number, 30)
      rl.draw_text_ex(font, number, rl.Vector2(int(circle_x - size.x // 2), int(circle_y - size.y // 2)), 30, 0, rl.WHITE)
      rl.draw_text_ex(font, "\n".join(wrapped), rl.Vector2(text_x, y), 47, 0.0, rl.BLACK)
      y += text_height + 40
    return y

  def _render_qr(self, rect: rl.Rectangle) -> None:
    font = gui_app.font(FontWeight.BOLD)
    if not self._qr_texture:
      rl.draw_rectangle_rounded(rect, 0.1, 20, rl.Color(240, 240, 240, 255))
      message = tr("Connect this comma to Wi-Fi or a phone's hotspot") if not self._url else tr("QR Code Error")
      lines = wrap_text(font, message, 40, int(rect.width - 40))
      rl.draw_text_ex(font, "\n".join(lines), rl.Vector2(rect.x + 20, rect.y + rect.height // 2 - len(lines) * 20), 40, 0.0, rl.BLACK)
      return
    source = rl.Rectangle(0, 0, self._qr_texture.width, self._qr_texture.height)
    rl.draw_texture_pro(self._qr_texture, source, rect, rl.Vector2(0, 0), 0, rl.WHITE)
    # the address under the code, for typing it in instead
    address = (self._url or "").removeprefix("http://")
    size = measure_text_cached(font, address, 45)
    rl.draw_text_ex(font, address, rl.Vector2(rect.x + (rect.width - size.x) / 2, rect.y + rect.height + 15), 45, 0.0, rl.BLACK)

  def __del__(self):
    if self._qr_texture and self._qr_texture.id != 0:
      rl.unload_texture(self._qr_texture)
