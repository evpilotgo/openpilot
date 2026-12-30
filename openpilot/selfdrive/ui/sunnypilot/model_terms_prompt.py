"""
EVPilot: asks for the terms of one of our models when it was picked in the sunnylink dashboard.

The request stays in ModelManager_DownloadRef while this asks. Accepting lets the model manager download it, declining
removes the request, and a request that goes away (canceled in the dashboard, or the truck was turned on) closes the question.
"""
import time
from collections.abc import Callable

from openpilot.selfdrive.ui.ui_state import device, ui_state
from openpilot.sunnypilot.models import evpilot_terms
from openpilot.system.ui.lib.application import gui_app
from openpilot.system.ui.widgets import Widget

CHECK_INTERVAL = 0.5  # seconds


class ModelTermsPrompt:
  def __init__(self, make_dialog: Callable[[Callable[[], None], Callable[[], None]], Widget], blocked: Callable[[], bool]):
    """make_dialog(on_accept, on_decline): the device's own dialog. blocked: something is open that can't be covered"""
    self._make_dialog = make_dialog
    self._blocked = blocked
    self._ref: str | None = None
    self._dialog: Widget | None = None
    self._last_check = 0.0
    self._woken_for: str | None = None
    ui_state.update_callbacks.append(self.wake)
    gui_app.add_nav_stack_tick(self.tick)

  def _due(self) -> bool:
    if (now := time.monotonic()) - self._last_check < CHECK_INTERVAL:
      return False
    self._last_check = now
    return True

  def _waiting(self) -> str | None:
    return None if ui_state.started or self._blocked() else evpilot_terms.waiting_for_driver(ui_state.params)

  def wake(self) -> None:
    """turns the screen on once for a new request. nothing is drawn while it's off, so tick doesn't run then"""
    if device.awake or not self._due():
      return
    ref = self._waiting()
    if ref is not None and ref != self._woken_for:
      device._reset_interactive_timeout()
    self._woken_for = ref

  def tick(self) -> None:
    if not self._due():
      return
    ref = self._waiting()
    if ref != self._ref:
      self._close()
      self._ref = ref
      if ref is not None:
        self._woken_for = ref
        device._reset_interactive_timeout()
        self._open(ref)
    elif ref is not None and device.awake and not gui_app.widget_in_stack(self._dialog):
      self._open(ref)  # the comma four closes everything when the screen turns off: ask again when it's back on

  def _open(self, ref: str) -> None:
    self._dialog = self._make_dialog(lambda: evpilot_terms.accept(ui_state.params, ref), lambda: self._decline(ref))
    gui_app.push_widget(self._dialog)

  def _close(self) -> None:
    if self._dialog is not None and gui_app.get_active_widget() is self._dialog:
      gui_app.pop_widget()
    self._dialog = None

  @staticmethod
  def _decline(ref: str) -> None:
    if ui_state.params.get("ModelManager_DownloadRef") == ref:
      ui_state.params.remove("ModelManager_DownloadRef")
