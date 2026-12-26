"""comma four (small screen) Developer item for the Rivian navigation sync.

Not signed in: tap to sign in (email, password, then the 2FA code when Rivian asks).
Signed in: tap for a small page with "vehicle" (pick which Rivian on the account the
comma follows; takes effect the next time the car turns on) and "sign out".

Network calls run on a thread. Only Rivian's session token is saved (see
selfdrive/navigation/rivian_auth.py). The comma four keyboard has no hidden-password
mode, so the password shows while you type it. It is never saved.
"""

from __future__ import annotations

import threading
import time
from collections.abc import Callable
from typing import Any

from openpilot.selfdrive.navigation import rivian_auth
from openpilot.selfdrive.ui import ui_state as _ui_state_mod
from openpilot.selfdrive.ui.mici.widgets.button import BigButton
from openpilot.selfdrive.ui.mici.widgets.dialog import BigConfirmationDialog, BigDialog, BigInputDialog
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.widgets.scroller import NavScroller

REFRESH_S = 2.0
RESULT_TTL_S = 30.0
LOGIN_AWAKE_S = 180
DESCRIPTION = ("Sign in to Rivian so the comma follows the destination set on the Rivian's screen, " +
               "including the next stop and charging stops. Needs navigation on. Only Rivian's sign-in token is kept.")


def _valid_otp(text: str) -> bool:
  digits = text.strip().replace(" ", "")
  return len(digits) >= 4 and digits.isdigit()


class _Awake:
  """Extends the 30 s offroad screen/settings timeout during sign-in and 2FA."""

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


class _LoginInputDialog(BigInputDialog):
  """BigInputDialog that keeps the screen awake and can open on MiciKeyboard's numbers layer."""

  def __init__(self, hint: str, default_text: str = "", minimum_length: int = 1,
               confirm_callback: Callable[[str], None] | None = None,
               text_validator: Callable[[str], bool] | None = None,
               awake: _Awake | None = None, start_on_numbers: bool = False) -> None:
    super().__init__(hint, default_text=default_text, minimum_length=minimum_length,
                     confirm_callback=confirm_callback, text_validator=text_validator)
    self._awake = awake
    if start_on_numbers:
      # Assign _current_keys directly (not _set_keys) before first render so key.original_position
      # is initialized by _lay_out_keys instead of being locked at (0, KEY_TOUCH_AREA_OFFSET).
      self._keyboard._current_keys = self._keyboard._special_keys
    if self._awake is not None:
      self._awake.hold(self)

  def show_event(self) -> None:
    super().show_event()
    if self._awake is not None:
      self._awake.hold(self)

  def hide_event(self) -> None:
    super().hide_event()
    if self._awake is not None:
      self._awake.drop(self)


class _RetryDialog(BigDialog):
  """Error dialog that holds the awake timer and runs on_close once dismissed."""

  def __init__(self, title: str, message: str, awake: _Awake, on_close: Callable[[], None]) -> None:
    super().__init__(title, message)
    self._awake = awake
    self._on_close: Callable[[], None] | None = on_close
    self._awake.hold(self)

  def show_event(self) -> None:
    super().show_event()
    self._awake.hold(self)

  def hide_event(self) -> None:
    super().hide_event()
    on_close, self._on_close = self._on_close, None
    if on_close is not None:
      on_close()
    self._awake.drop(self)


class _ChoicePage(NavScroller):
  def __init__(self, on_cancel: Callable[[], None] | None = None, awake: _Awake | None = None) -> None:
    super().__init__()
    self._on_cancel = on_cancel
    self._awake = awake
    self._chosen = False
    if self._awake is not None:
      self._awake.hold(self)

  def choose(self, action: Callable[[], None]) -> None:
    self._chosen = True
    self.dismiss(action)

  def show_event(self) -> None:
    super().show_event()
    if self._awake is not None:
      self._awake.hold(self)

  def hide_event(self) -> None:
    super().hide_event()
    if self._awake is not None:
      self._awake.drop(self)
    if not self._chosen and self._on_cancel is not None:
      on_cancel, self._on_cancel = self._on_cancel, None
      on_cancel()


def push_choices(items: list[tuple[str, str, Callable[[], None]]],
                 on_cancel: Callable[[], None] | None = None,
                 awake: _Awake | None = None) -> None:
  """Push a page of BigButtons (text, value, action). A tap closes the page, then runs the action."""
  page = _ChoicePage(on_cancel=on_cancel, awake=awake)
  buttons = []
  for text, value, action in items:
    btn = BigButton(text, value)
    btn.set_click_callback(lambda action=action: page.choose(action))
    buttons.append(btn)
  page._scroller.add_widgets(buttons)
  gui_app.push_widget(page)


class RivianLoginButtonMici(BigButton):
  def __init__(self) -> None:
    super().__init__("rivian nav sync", "not signed in", description=DESCRIPTION)
    self._shown_value = "not signed in"
    self.set_click_callback(self._on_click)
    self._awake = _Awake()
    self._login: rivian_auth.RivianLogin | None = None
    self._email = ""
    self._otp_where = "your phone or email"
    self._token = ""
    self._busy = ""
    self._run_id = 0
    self._result: tuple[float, Callable[[], None]] | None = None
    self._lock = threading.Lock()
    self._summary: dict[str, Any] = {}
    self._last_refresh = 0.0
    self._refresh(force=True)

  # ---- state ----

  def _signed_in(self) -> bool:
    return bool(self._summary.get("signed_in")) and not self._summary.get("signed_out_by_rivian")

  def _refresh(self, force: bool = False) -> None:
    now = time.monotonic()
    if not force and now - self._last_refresh < REFRESH_S:
      return
    self._last_refresh = now
    self._summary = rivian_auth.summary()
    if self._busy:
      value = self._busy
    elif not self._summary.get("signed_in"):
      value = "not signed in"
    elif self._summary.get("signed_out_by_rivian"):
      value = "signed out, tap to sign in"
    else:
      value = self._summary.get("vehicle_name") or "signed in"
    if value != self._shown_value:
      self._shown_value = value
      self.set_value(value)

  def _update_state(self) -> None:
    super()._update_state()
    with self._lock:
      queued, self._result = self._result, None
    if queued is not None:
      queued_at, callback = queued
      if time.monotonic() - queued_at <= RESULT_TTL_S:
        callback()
      else:
        self._reset()
    self._refresh()

  def _defer(self, callback: Callable[[], None]) -> None:
    with self._lock:
      self._result = (time.monotonic(), callback)

  # ---- tap ----

  def _on_click(self) -> None:
    if self._busy:
      return
    if self._signed_in():
      name = self._summary.get("vehicle_name") or ""
      push_choices([("vehicle", name, self._change_vehicle),
                    ("sign out", "", self._confirm_sign_out)])
      return
    gui_app.push_widget(_LoginInputDialog("rivian email...", default_text=self._email,
                                          minimum_length=3, confirm_callback=self._on_email,
                                          awake=self._awake))

  def _confirm_sign_out(self) -> None:
    icon = gui_app.texture("icons_mici/setup/warning.png", 64, 64)
    gui_app.push_widget(BigConfirmationDialog("slide to sign out", icon, self._sign_out, red=True))

  def _sign_out(self) -> None:
    rivian_auth.sign_out()
    self._refresh(force=True)

  # ---- change vehicle (signed in) ----

  def _change_vehicle(self) -> None:
    self._run("loading vehicles...", rivian_auth.account_vehicles, self._after_account_vehicles)

  def _after_account_vehicles(self, vehicles: list[rivian_auth.Vehicle]) -> None:
    if not vehicles:
      self._show("rivian vehicle", "No vehicles on this Rivian account.")
    elif len(vehicles) == 1:
      self._show("rivian vehicle", f"{vehicles[0].name} is the only vehicle on this account.")
    else:
      current = self._summary.get("vehicle_id")
      push_choices([(v.name, "following" if v.id == current else "", lambda v=v: self._switch(v)) for v in vehicles])

  def _switch(self, vehicle: rivian_auth.Vehicle) -> None:
    try:
      rivian_auth.set_vehicle(vehicle)
    except Exception as err:
      self._show("rivian vehicle", rivian_auth.friendly_error(err))
      return
    self._refresh(force=True)
    self._show("rivian vehicle", f"The comma will follow {vehicle.name} the next time the car turns on.")

  # ---- sign in ----

  def _on_email(self, email: str) -> None:
    self._email = email.strip()
    if self._email:
      gui_app.push_widget(_LoginInputDialog("rivian password...", confirm_callback=self._on_password,
                                            awake=self._awake))
    else:
      self._awake.clear()

  def _on_password(self, password: str) -> None:
    if not password:
      self._awake.clear()
      return
    self._login = rivian_auth.RivianLogin()
    login = self._login
    self._run("signing in...", lambda: login.start(self._email, password), self._after_start)

  def _after_start(self, step: rivian_auth.LoginStep) -> None:
    if step.token:
      self._got_token(step.token)
      return
    self._otp_where = step.otp_sent_to or "your phone or email"
    self._prompt_code()

  def _prompt_code(self) -> None:
    gui_app.push_widget(_LoginInputDialog(f"code sent to {self._otp_where}...",
                                          minimum_length=4,
                                          text_validator=_valid_otp,
                                          confirm_callback=self._on_code,
                                          awake=self._awake,
                                          start_on_numbers=True))

  def _on_code(self, code: str) -> None:
    login = self._login
    if login is None or not code.strip():
      self._reset()
      return
    self._run("signing in...", lambda: login.verify(code), self._got_token, on_error=self._on_code_error)

  def _on_code_error(self, err: Exception) -> None:
    msg = rivian_auth.friendly_error(err)
    if rivian_auth.can_retry_otp(err) and self._login is not None:
      self._busy = ""
      self._refresh(force=True)

      def reopen_code() -> None:
        self._awake.hold(self)

        def push() -> None:
          if self._login is not None:
            self._prompt_code()
          self._awake.drop(self)

        self._defer(push)

      gui_app.push_widget(_RetryDialog("rivian", msg, self._awake, reopen_code))
      self._awake.drop(self)
      return
    self._finish_error(msg)

  def _got_token(self, token: str) -> None:
    self._token = token
    login = self._login
    if login is None:
      self._reset()
      return
    self._run("signing in...", lambda: login.vehicles(token), self._after_vehicles)

  def _after_vehicles(self, vehicles: list[rivian_auth.Vehicle]) -> None:
    if not vehicles:
      self._finish_error("No vehicles on this Rivian account.")
    elif len(vehicles) == 1:
      self._save(vehicles[0])
    else:
      push_choices([(v.name, "", lambda v=v: self._save(v)) for v in vehicles],
                   on_cancel=self._reset, awake=self._awake)

  def _save(self, vehicle: rivian_auth.Vehicle) -> None:
    try:
      rivian_auth.save_session(self._token, vehicle)
    except OSError:
      self._reset()
      self._show("rivian sign-in", "Couldn't save the sign-in on the comma. Try again.")
      return
    self._reset()
    self._show("signed in", f"The comma will follow {vehicle.name}'s navigation.")

  # ---- helpers ----

  def _show(self, title: str, message: str) -> None:
    gui_app.push_widget(BigDialog(title, message))

  def _reset(self) -> None:
    self._run_id += 1
    self._awake.clear()
    self._login = None
    self._token = ""
    self._busy = ""
    self._refresh(force=True)

  def _finish_error(self, message: str) -> None:
    self._reset()
    self._show("rivian", message)

  def _run(self, label: str, work: Callable[[], Any], then: Callable[[Any], None],
           on_error: Callable[[Exception], None] | None = None) -> None:
    self._run_id += 1
    run_id = self._run_id
    self._busy = label
    self._awake.hold(self)
    self._refresh(force=True)

    def worker() -> None:
      try:
        value = work()

        def done() -> None:
          self._done(then, value)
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

  def _done(self, then: Callable[[Any], None], value: Any) -> None:
    self._busy = ""
    run_id = self._run_id
    then(value)
    if self._run_id == run_id:
      self._awake.drop(self)
    self._refresh(force=True)
