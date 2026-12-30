from types import SimpleNamespace as NS

import pytest

from openpilot.selfdrive.ui.sunnypilot import model_terms_prompt as mod

REF = "ModelManager_DownloadRef"


class Sim:
  def __init__(self, monkeypatch):
    self.params: dict = {}
    self.accepted: set = set()
    self.stack: list = ["main"]
    self.device = NS(awake=True, resets=0)
    self.device._reset_interactive_timeout = self._reset
    self.ui = NS(started=False, params=NS(get=self.params.get, remove=lambda k: self.params.pop(k, None)), update_callbacks=[])
    self.blocked = False
    gui = NS(add_nav_stack_tick=lambda f: None, push_widget=self.stack.append, pop_widget=self.stack.pop,
             get_active_widget=lambda: self.stack[-1], widget_in_stack=lambda w: w in self.stack)
    terms = NS(waiting_for_driver=lambda p: r if (r := self.params.get(REF)) and r not in self.accepted else None,
               accept=lambda p, ref: self.accepted.add(ref))
    for name, value in (("ui_state", self.ui), ("device", self.device), ("gui_app", gui), ("evpilot_terms", terms), ("CHECK_INTERVAL", 0)):
      monkeypatch.setattr(mod, name, value)
    self.prompt = mod.ModelTermsPrompt(lambda yes, no: NS(yes=yes, no=no), lambda: self.blocked)

  def _reset(self):
    self.device.resets += 1
    self.device.awake = True

  def run(self):
    for callback in self.ui.update_callbacks:  # always
      callback()
    if self.device.awake:  # only while drawing
      self.prompt.tick()

  @property
  def dialog(self):
    return self.stack[-1] if self.stack[-1] != "main" else None

  def answer(self, yes):
    dialog = self.stack.pop()
    (dialog.yes if yes else dialog.no)()
    self.run()


@pytest.fixture
def sim(monkeypatch):
  return Sim(monkeypatch)


def test_accept(sim):
  sim.run()
  assert sim.dialog is None
  sim.params[REF] = "a"
  sim.run()
  sim.run()
  assert len(sim.stack) == 2  # asked once
  sim.answer(True)
  assert sim.accepted == {"a"} and sim.params[REF] == "a" and sim.dialog is None  # the manager takes it from here


def test_decline_removes_the_request(sim):
  sim.params[REF] = "a"
  sim.run()
  sim.answer(False)
  assert REF not in sim.params and not sim.accepted and sim.dialog is None


def test_wakes_the_screen_once(sim):
  sim.device.awake = False
  sim.run()
  assert not sim.device.awake
  sim.params[REF] = "a"
  sim.run()
  assert sim.device.awake and sim.dialog
  # nobody answered: the screen turns off, and the comma four closes everything
  sim.stack[:] = ["main"]
  sim.device.awake = False
  for _ in range(5):
    sim.run()
  assert not sim.device.awake and sim.dialog is None
  sim.device.awake = True  # touched
  sim.run()
  assert sim.dialog


def test_canceled_in_the_dashboard(sim):
  sim.params[REF] = "a"
  sim.run()
  sim.params.pop(REF)
  sim.run()
  assert sim.dialog is None


def test_another_model_instead(sim):
  sim.params[REF] = "a"
  sim.run()
  sim.params[REF] = "b"
  sim.run()
  assert len(sim.stack) == 2
  sim.answer(True)
  assert sim.accepted == {"b"}


@pytest.mark.parametrize("why", ["started", "onboarding"])
def test_not_while_driving_or_setting_up(sim, why):
  sim.params[REF] = "a"
  sim.ui.started, sim.blocked = why == "started", why == "onboarding"
  sim.run()
  assert sim.dialog is None
  sim.ui.started = sim.blocked = False
  sim.run()
  assert sim.dialog
  sim.ui.started = True  # the truck was turned on
  sim.run()
  assert sim.dialog is None
