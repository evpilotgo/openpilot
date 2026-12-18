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
from openpilot.selfdrive.ui.mici.widgets.button import BigButton
from openpilot.selfdrive.ui.mici.widgets.dialog import BigDialog, BigInputDialog, BigConfirmationDialog
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.widgets.scroller import NavScroller

REFRESH_S = 2.0
DESCRIPTION = ("Sign in to Rivian so the comma follows the destination set on the Rivian's screen, " +
               "including the next stop and charging stops. Needs navigation on. Only Rivian's sign-in token is kept.")


def push_choices(items: list[tuple[str, str, Callable[[], None]]]) -> None:
  """Push a page of BigButtons (text, value, action). A tap closes the page, then runs the action."""
  page = NavScroller()
  buttons = []
  for text, value, action in items:
    btn = BigButton(text, value)
    btn.set_click_callback(lambda action=action: page.dismiss(action))
    buttons.append(btn)
  page._scroller.add_widgets(buttons)
  gui_app.push_widget(page)


class RivianLoginButtonMici(BigButton):
  def __init__(self) -> None:
    super().__init__("rivian nav sync", "not signed in", description=DESCRIPTION)
    self.set_click_callback(self._on_click)
    self._login: rivian_auth.RivianLogin | None = None
    self._email = ""
    self._token = ""
    self._busy = ""
    self._result: Callable[[], None] | None = None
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
    if value != self.get_value():
      self.set_value(value)

  def _update_state(self) -> None:
    super()._update_state()
    with self._lock:
      result, self._result = self._result, None
    if result:
      result()
    self._refresh()

  # ---- tap ----

  def _on_click(self) -> None:
    if self._busy:
      return
    if self._signed_in():
      name = self._summary.get("vehicle_name") or ""
      push_choices([("vehicle", name, self._change_vehicle),
                    ("sign out", "", self._confirm_sign_out)])
      return
    gui_app.push_widget(BigInputDialog("rivian email...", minimum_length=3, confirm_callback=self._on_email))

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
      gui_app.push_widget(BigInputDialog("rivian password...", confirm_callback=self._on_password))

  def _on_password(self, password: str) -> None:
    if not password:
      return
    self._login = rivian_auth.RivianLogin()
    login = self._login
    self._run("signing in...", lambda: login.start(self._email, password), self._after_start)

  def _after_start(self, step: rivian_auth.LoginStep) -> None:
    if step.token:
      self._got_token(step.token)
      return
    where = step.otp_sent_to or "your phone or email"
    gui_app.push_widget(BigInputDialog(f"code sent to {where}...", minimum_length=4, confirm_callback=self._on_code))

  def _on_code(self, code: str) -> None:
    login = self._login
    if login is None or not code.strip():
      return
    self._run("signing in...", lambda: login.verify(code), self._got_token)

  def _got_token(self, token: str) -> None:
    self._token = token
    login = self._login
    assert login is not None
    self._run("signing in...", lambda: login.vehicles(token), self._after_vehicles)

  def _after_vehicles(self, vehicles: list[rivian_auth.Vehicle]) -> None:
    if not vehicles:
      self._finish_error("No vehicles on this Rivian account.")
    elif len(vehicles) == 1:
      self._save(vehicles[0])
    else:
      push_choices([(v.name, "", lambda v=v: self._save(v)) for v in vehicles])

  def _save(self, vehicle: rivian_auth.Vehicle) -> None:
    rivian_auth.save_session(self._token, vehicle)
    self._reset()
    self._show("signed in", f"The comma will follow {vehicle.name}'s navigation.")

  # ---- helpers ----

  def _show(self, title: str, message: str) -> None:
    gui_app.push_widget(BigDialog(title, message))

  def _reset(self) -> None:
    self._login = None
    self._token = ""
    self._busy = ""
    self._refresh(force=True)

  def _finish_error(self, message: str) -> None:
    self._reset()
    self._show("rivian", message)

  def _run(self, label: str, work: Callable[[], Any], then: Callable[[Any], None]) -> None:
    self._busy = label
    self._refresh(force=True)

    def worker() -> None:
      try:
        value = work()
        done: Callable[[], None] = lambda: self._done(then, value)  # noqa: E731
      except Exception as err:  # network or Rivian error; never shows the password
        msg = rivian_auth.friendly_error(err)
        done = lambda: self._finish_error(msg)  # noqa: E731
      with self._lock:
        self._result = done

    threading.Thread(target=worker, daemon=True).start()

  def _done(self, then: Callable[[Any], None], value: Any) -> None:
    self._busy = ""
    then(value)
    self._refresh(force=True)
