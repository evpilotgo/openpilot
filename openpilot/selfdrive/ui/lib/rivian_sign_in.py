"""What the two Rivian sign-in screens share: keeping the screen on during a sign-in, and network calls on a thread."""

from __future__ import annotations

import threading
import time
from collections.abc import Callable
from typing import Any

from openpilot.selfdrive.ui import ui_state as _ui_state_mod

REFRESH_S = 2.0  # how often the screens read the sign-in's state
LOGIN_AWAKE_S = 180


class Awake:
  """Extends the 30 s offroad screen/settings timeout during sign-in and 2FA, while anything holds it."""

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


class Background:
  """Runs one network call at a time on a thread and hands its result to the UI thread, which calls poll every frame.
  Starting another one or cancel() drops a result that is still on its way."""

  def __init__(self, result_ttl: float, on_expired: Callable[[], None]) -> None:
    """A result the UI thread gets to only after [result_ttl] seconds (the screen was off) isn't used: on_expired runs instead"""
    self.run_id = 0
    self._ttl = result_ttl
    self._on_expired = on_expired
    self._result: tuple[float, Callable[[], None]] | None = None
    self._lock = threading.Lock()

  def run(self, work: Callable[[], Any], then: Callable[[Any], None], on_error: Callable[[Exception], None]) -> None:
    self.run_id += 1
    run_id = self.run_id

    def worker() -> None:
      try:
        value = work()

        def done() -> None:
          then(value)
      except Exception as err:  # network or Rivian error; never shows the password
        def done(err: Exception = err) -> None:
          on_error(err)
      with self._lock:
        if run_id == self.run_id:
          self._result = (time.monotonic(), done)

    threading.Thread(target=worker, daemon=True).start()

  def cancel(self) -> None:
    self.run_id += 1

  def defer(self, callback: Callable[[], None]) -> None:
    """Runs it on the next poll"""
    with self._lock:
      self._result = (time.monotonic(), callback)

  def poll(self) -> None:
    with self._lock:
      queued, self._result = self._result, None
    if queued is not None:
      queued_at, callback = queued
      (callback if time.monotonic() - queued_at <= self._ttl else self._on_expired)()
