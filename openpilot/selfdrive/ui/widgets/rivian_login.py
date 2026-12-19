"""Developer menu item: sign in to Rivian so the comma follows the Rivian's navigation.

SIGN IN asks for the Rivian email, the password (hidden) and, when Rivian asks for it,
the 2FA code, all on the comma's own keyboard. Network calls run on a thread so the
UI never blocks. Only the session token is saved (see selfdrive/navigation/rivian_auth.py).
"""

from __future__ import annotations

import threading
import time
from collections.abc import Callable
from enum import Enum
from typing import Any

import raylib_nb as rl

from openpilot.selfdrive.navigation import rivian_auth
from openpilot.selfdrive.ui import ui_state as _ui_state_mod
from openpilot.system.ui.lib.application import FontWeight, gui_app
from openpilot.system.ui.lib.multilang import tr, tr_noop
from openpilot.system.ui.lib.text_measure import measure_text_cached
from openpilot.system.ui.widgets import DialogResult
from openpilot.system.ui.widgets.button import Button, ButtonStyle
from openpilot.system.ui.widgets.confirm_dialog import ConfirmDialog, alert_dialog
from openpilot.system.ui.widgets.keyboard import Keyboard
from openpilot.system.ui.widgets.list_view import (
  BUTTON_BORDER_RADIUS, BUTTON_FONT_SIZE, BUTTON_HEIGHT, BUTTON_WIDTH, ItemAction, ListItem,
)
from openpilot.system.ui.widgets.option_dialog import MultiOptionDialog

VALUE_FONT_SIZE = 48
REFRESH_S = 2.0
LOGIN_AWAKE_S = 180
RESULT_TTL_S = 60.0

DESCRIPTION = tr_noop(
  "Sign in to your Rivian account so the comma follows the destination set on the Rivian's screen, " +
  "including the next stop and charging stops. Needs Navigation on. Your password and 2FA code are not saved; " +
  "only Rivian's sign-in token is kept on this device. Using a second driver account on the Rivian is safest.")


class _Awake:
  """Extends openpilot's 30 s offroad settings timeout during sign-in and 2FA entry."""

  def __init__(self) -> None:
    self._holders: set[int] = set()
    self._prev: Any = None

  def _apply(self, value: Any) -> None:
    fn = getattr(getattr(_ui_state_mod, "device", None), "set_override_interactive_timeout", None)
    if fn is not None:
      try:
        fn(value)
      except TypeError:
        pass

  def hold(self, owner: object) -> None:
    if not self._holders:
      self._prev = getattr(getattr(_ui_state_mod, "device", None), "_override_interactive_timeout", None)
    self._holders.add(id(owner))
    self._apply(LOGIN_AWAKE_S)

  def drop(self, owner: object) -> None:
    if id(owner) in self._holders:
      self._holders.discard(id(owner))
      if not self._holders:
        self._apply(self._prev)

  def clear(self) -> None:
    if self._holders:
      self._holders.clear()
      self._apply(self._prev)


class State(Enum):
  SIGN_IN = tr_noop("SIGN IN")
  WORKING = tr_noop("WAIT")
  MANAGE = tr_noop("MANAGE")


class RivianLoginAction(ItemAction):
  MAX_WIDTH = 600

  def __init__(self) -> None:
    super().__init__(self.MAX_WIDTH, True)
    self._font = gui_app.font(FontWeight.NORMAL)
    self._button = Button("", click_callback=self._on_click, button_style=ButtonStyle.LIST_ACTION,
                          border_radius=BUTTON_BORDER_RADIUS, font_size=BUTTON_FONT_SIZE)
    self._email_kb = Keyboard(min_text_size=3)
    self._password_kb = Keyboard(min_text_size=1, password_mode=True, show_password_toggle=True)
    self._code_kb = Keyboard(min_text_size=4)
    self._awake = _Awake()

    self._login: rivian_auth.RivianLogin | None = None
    self._email = ""
    self._otp_where = ""
    self._token = ""
    self._busy_text = ""
    self._run_id = 0
    self._vehicles: list[rivian_auth.Vehicle] = []
    self._option_dialog: MultiOptionDialog | None = None
    self._result: tuple[float, Callable[[], None]] | None = None
    self._lock = threading.Lock()
    self._summary: dict[str, Any] = {}
    self._last_refresh = 0.0
    self._state = State.SIGN_IN
    self._refresh(force=True)

  def set_touch_valid_callback(self, touch_callback: Callable[[], bool]) -> None:
    super().set_touch_valid_callback(touch_callback)
    self._button.set_touch_valid_callback(touch_callback)

  # ---- state ----

  def _refresh(self, force: bool = False) -> None:
    now = time.monotonic()
    if not force and now - self._last_refresh < REFRESH_S:
      return
    self._last_refresh = now
    self._summary = rivian_auth.summary()
    if self._state != State.WORKING:
      self._state = State.MANAGE if self._summary.get("signed_in") else State.SIGN_IN

  def _value_text(self) -> str:
    s = self._summary
    if self._state == State.WORKING:
      return self._busy_text or tr("Signing in...")
    if not s.get("signed_in"):
      return ""
    if s.get("signed_out_by_rivian"):
      return tr("Rivian signed out, sign in again")
    return s.get("vehicle_name", "Rivian")

  def _update_state(self) -> None:
    super()._update_state()
    with self._lock:
      queued, self._result = self._result, None
    if queued is not None:
      queued_at, callback = queued
      if time.monotonic() - queued_at <= RESULT_TTL_S:
        callback()
      else:
        self._reset_flow()
    self._refresh()

  def _render(self, rect: rl.Rectangle) -> bool:
    if text := self._value_text():
      size = measure_text_cached(self._font, text, VALUE_FONT_SIZE)
      rl.draw_text_ex(self._font, text,
                      rl.Vector2(rect.x + rect.width - BUTTON_WIDTH - size.x - 30, rect.y + (rect.height - size.y) / 2),
                      VALUE_FONT_SIZE, 1.0, rl.Color(170, 170, 170, 255))
    button_rect = rl.Rectangle(rect.x + rect.width - BUTTON_WIDTH, rect.y + (rect.height - BUTTON_HEIGHT) / 2,
                               BUTTON_WIDTH, BUTTON_HEIGHT)
    signed_out = self._summary.get("signed_out_by_rivian")
    self._button.set_text(tr(State.SIGN_IN.value) if signed_out and self._state == State.MANAGE else tr(self._state.value))
    self._button.set_enabled(self._state != State.WORKING)
    self._button.set_rect(button_rect)
    self._button.render(button_rect)
    return False

  # ---- flow ----

  def _on_click(self) -> None:
    if self._state == State.WORKING:
      return
    if self._state == State.MANAGE and not self._summary.get("signed_out_by_rivian"):
      car_name = self._summary.get("vehicle_name") or "Rivian"
      opts = [tr("Switch vehicle ({})").format(car_name), tr("Sign out")]
      self._option_dialog = MultiOptionDialog(tr("Rivian Navigation Sync"), opts, opts[0],
                                              callback=lambda r: self._on_manage_choice(r, opts))
      gui_app.push_widget(self._option_dialog)
      return
    self._awake.hold(self)
    self._email_kb.reset()
    if self._email and hasattr(self._email_kb, "set_text"):
      self._email_kb.set_text(self._email)
    self._email_kb.set_title(tr("Rivian email"), tr("The account the Rivian is set up with"))
    self._email_kb.set_callback(self._on_email)
    gui_app.push_widget(self._email_kb)

  def _on_manage_choice(self, result: DialogResult, opts: list[str]) -> None:
    dlg = self._option_dialog
    self._option_dialog = None
    if result != DialogResult.CONFIRM or dlg is None:
      return
    if dlg.selection == opts[0]:
      self._run(tr("Loading vehicles..."), rivian_auth.account_vehicles, self._after_account_vehicles)
    elif dlg.selection == opts[1]:
      gui_app.push_widget(ConfirmDialog(tr("Sign out of Rivian on this comma?"), tr("Sign Out"),
                                        callback=self._on_sign_out_confirm))

  def _after_account_vehicles(self, vehicles: list[rivian_auth.Vehicle]) -> None:
    self._reset_flow()
    if not vehicles:
      gui_app.push_widget(alert_dialog(tr("No vehicles on this Rivian account.")))
    elif len(vehicles) == 1:
      gui_app.push_widget(alert_dialog(tr("{} is the only vehicle on this account.").format(vehicles[0].name)))
    else:
      self._vehicles = vehicles
      names = [f"{i + 1}. {v.name}" for i, v in enumerate(vehicles)]
      cur_id = self._summary.get("vehicle_id")
      cur_idx = next((i for i, v in enumerate(vehicles) if v.id == cur_id), 0)
      self._option_dialog = MultiOptionDialog(tr("Which Rivian?"), names, names[cur_idx],
                                              callback=lambda r: self._on_switch_vehicle(r, names))
      gui_app.push_widget(self._option_dialog)

  def _on_switch_vehicle(self, result: DialogResult, names: list[str]) -> None:
    dlg = self._option_dialog
    self._option_dialog = None
    vehicles, self._vehicles = self._vehicles, []
    if result != DialogResult.CONFIRM or dlg is None or dlg.selection not in names:
      return
    chosen = vehicles[names.index(dlg.selection)]
    try:
      rivian_auth.set_vehicle(chosen)
    except Exception as err:
      gui_app.push_widget(alert_dialog(rivian_auth.friendly_error(err)))
      return
    self._refresh(force=True)
    gui_app.push_widget(alert_dialog(tr("The comma will follow {} the next time the car turns on.").format(chosen.name)))

  def _on_sign_out_confirm(self, result: DialogResult) -> None:
    if result == DialogResult.CONFIRM:
      rivian_auth.sign_out()
      self._refresh(force=True)

  def _on_email(self, result: DialogResult) -> None:
    if result != DialogResult.CONFIRM or not (email := self._email_kb.text.strip()):
      self._awake.clear()
      return
    self._email = email
    self._awake.hold(self)
    self._password_kb.reset()
    self._password_kb.set_title(tr("Rivian password"), email)
    self._password_kb.set_callback(self._on_password)
    gui_app.push_widget(self._password_kb)

  def _on_password(self, result: DialogResult) -> None:
    password = self._password_kb.text
    self._password_kb.clear()
    if result != DialogResult.CONFIRM or not password:
      self._awake.clear()
      return
    self._login = rivian_auth.RivianLogin()
    login = self._login
    self._run(tr("Signing in..."), lambda: login.start(self._email, password), self._after_start)

  def _after_start(self, step: rivian_auth.LoginStep) -> None:
    if step.token:
      self._got_token(step.token)
      return
    self._otp_where = step.otp_sent_to or tr("your phone or email")
    self._prompt_code()

  def _prompt_code(self) -> None:
    self._awake.hold(self)
    self._state = State.SIGN_IN
    self._code_kb.reset()
    if hasattr(self._code_kb, "_layout_name"):
      self._code_kb._layout_name = "numbers"
    elif hasattr(self._code_kb, "_layout"):
      self._code_kb._layout = "numbers"
    self._code_kb.set_title(tr("Rivian verification code"), tr("Sent to {}").format(self._otp_where))
    self._code_kb.set_callback(self._on_code)
    gui_app.push_widget(self._code_kb)

  def _on_code(self, result: DialogResult) -> None:
    code = self._code_kb.text.strip()
    self._code_kb.clear()
    if result != DialogResult.CONFIRM or not code or self._login is None:
      self._reset_flow()
      return
    login = self._login
    self._run(tr("Signing in..."), lambda: login.verify(code), self._got_token, on_error=self._on_code_error)

  def _on_code_error(self, err: Exception) -> None:
    msg = rivian_auth.friendly_error(err)
    if rivian_auth.can_retry_otp(err) and self._login is not None:
      self._state = State.SIGN_IN
      self._awake.hold(self)
      gui_app.push_widget(ConfirmDialog(msg, tr("Try Again"), callback=self._on_retry_code))
      return
    self._finish_error(msg)

  def _on_retry_code(self, result: DialogResult) -> None:
    if result == DialogResult.CONFIRM and self._login is not None:
      self._prompt_code()
    else:
      self._reset_flow()

  def _got_token(self, token: str) -> None:
    self._token = token
    login = self._login
    if login is None:
      self._reset_flow()
      return
    self._run(tr("Signing in..."), lambda: login.vehicles(token), self._after_vehicles)

  def _after_vehicles(self, vehicles: list[rivian_auth.Vehicle]) -> None:
    if not vehicles:
      self._finish_error(tr("No vehicles on this Rivian account."))
      return
    if len(vehicles) == 1:
      self._save(vehicles[0])
      return
    self._awake.hold(self)
    self._vehicles = vehicles
    names = [f"{i + 1}. {v.name}" for i, v in enumerate(vehicles)]
    self._option_dialog = MultiOptionDialog(tr("Which Rivian?"), names, names[0],
                                            callback=lambda r: self._on_vehicle(r, names))
    gui_app.push_widget(self._option_dialog)

  def _on_vehicle(self, result: DialogResult, names: list[str]) -> None:
    dialog = self._option_dialog
    if result != DialogResult.CONFIRM or dialog is None or dialog.selection not in names:
      self._reset_flow()
      return
    self._save(self._vehicles[names.index(dialog.selection)])

  def _save(self, vehicle: rivian_auth.Vehicle) -> None:
    try:
      rivian_auth.save_session(self._token, vehicle)
    except OSError:
      self._finish_error(tr("Couldn't save the sign-in on the comma. Try again."))
      return
    self._reset_flow()
    self._refresh(force=True)
    gui_app.push_widget(alert_dialog(tr("Signed in. The comma will follow {}'s navigation on the next drive.").format(vehicle.name)))

  def _reset_flow(self) -> None:
    self._run_id += 1
    self._awake.clear()
    self._login = None
    self._token = ""
    self._busy_text = ""
    self._vehicles = []
    self._option_dialog = None
    self._state = State.SIGN_IN
    self._refresh(force=True)

  def _finish_error(self, message: str) -> None:
    self._reset_flow()
    gui_app.push_widget(alert_dialog(message))

  def _run(self, label: str, work: Callable[[], Any], then: Callable[[Any], None],
           on_error: Callable[[Exception], None] | None = None) -> None:
    self._run_id += 1
    run_id = self._run_id
    self._busy_text = label
    self._state = State.WORKING
    self._awake.hold(self)

    def worker() -> None:
      try:
        value = work()

        def done() -> None:
          then(value)
      except Exception as err:  # network or Rivian error; never shows the password
        def done(err: Exception = err) -> None:
          if on_error is not None:
            on_error(err)
          else:
            self._finish_error(rivian_auth.friendly_error(err))
      with self._lock:
        if run_id == self._run_id:
          self._result = (time.monotonic(), done)

    threading.Thread(target=worker, daemon=True).start()


def rivian_login_item() -> ListItem:
  return ListItem(title=lambda: tr("Rivian Navigation Sync"), description=lambda: tr(DESCRIPTION),
                  action_item=RivianLoginAction())
