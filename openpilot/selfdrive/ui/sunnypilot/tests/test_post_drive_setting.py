from types import SimpleNamespace as NS

import pytest

from openpilot.selfdrive.ui.layouts import main as big
from openpilot.selfdrive.ui.mici.layouts import main as mici


@pytest.mark.parametrize("on", [True, False])
@pytest.mark.parametrize("device", ["big", "mici"])
def test_off_never_opens_but_the_drive_still_counts(monkeypatch, device, on):
  module = big if device == "big" else mici
  calls = []
  ui = NS(started=False, ignition=False, post_drive_screen=on, drive_recorder=NS(take=lambda: "drive"),
          sm={"carState": NS(standstill=True)})
  monkeypatch.setattr(module, "ui_state", ui)
  post_drive = NS(show=lambda drive, open_screen: calls.append((drive, open_screen)))
  if device == "big":
    layout = NS(_prev_onroad=False, _current_mode=big.MainState.ONROAD, _post_drive=post_drive)
    big.MainLayout._handle_onroad_transition(layout)
  else:
    layout = NS(_prev_ignition=False, _prev_onroad=False, _onroad_time_delay=None, _prev_standstill=True,
                _onboarding_window=None, _post_drive=post_drive)
    monkeypatch.setattr(mici, "gui_app", NS(widget_in_stack=lambda _: False, get_active_widget=lambda: layout))
    mici.MiciMainLayout._handle_transitions(layout)
  assert calls == [("drive", on)]
