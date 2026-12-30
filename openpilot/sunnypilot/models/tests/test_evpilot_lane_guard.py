import json
from types import SimpleNamespace

import pytest

from openpilot.sunnypilot.models import fetcher
from openpilot.sunnypilot.models.manager import ModelManagerSP
from openpilot.sunnypilot.models.tests.test_evpilot_terms import bundle
from openpilot.sunnypilot.selfdrive.controls.lib.lane_centering import LaneCentering

SLOT = "ModelManager_ActiveBundleChestnut"


class FakeParams(dict):
  def get(self, key, return_default=False):
    return super().get(key, 0 if return_default else None)

  def put(self, key, value, block=False):
    self[key] = value

  def remove(self, key):
    self.pop(key, None)


@pytest.fixture
def params(tmp_path, monkeypatch):
  (tmp_path / "evpilot_models_Chestnut.json").write_text(json.dumps({"bundles": [bundle("ours-1"), bundle("ours-2")]}))
  monkeypatch.setattr(fetcher, "EVPILOT_MODELS_DIR", tmp_path)
  monkeypatch.setattr(fetcher, "LOCAL_MODELS_DIR", tmp_path / "saved")
  return FakeParams()


def select(params, ref):
  params[SLOT] = fetcher.ModelParser.parse_models({"bundles": [bundle(ref)]})[0].to_dict()
  tick(params)


def tick(params):
  ModelManagerSP._turn_on_lane_guard(SimpleNamespace(params=params))


@pytest.mark.parametrize("before", list(LaneCentering))
def test_our_model_turns_lane_guard_on(params, before):
  params["LaneCentering"] = int(before)
  select(params, "ours-1")
  assert params["LaneCentering"] == LaneCentering.lane_guard


@pytest.mark.parametrize("before", list(LaneCentering))
def test_other_models_leave_the_setting_alone(params, before):
  params["LaneCentering"] = int(before)
  select(params, "sunnypilot-model")
  params.remove(SLOT)  # the default model
  tick(params)
  assert params["LaneCentering"] == before


def test_driver_can_turn_it_off_until_the_next_pick(params):
  select(params, "ours-1")
  params["LaneCentering"] = int(LaneCentering.off)
  tick(params)
  assert params["LaneCentering"] == LaneCentering.off
  select(params, "ours-2")
  assert params["LaneCentering"] == LaneCentering.lane_guard
  params["LaneCentering"] = int(LaneCentering.off)
  select(params, "sunnypilot-model")
  select(params, "ours-2")
  assert params["LaneCentering"] == LaneCentering.lane_guard
