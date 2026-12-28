import json
from unittest import mock

import pytest

from openpilot.sunnypilot.models import evpilot_terms, fetcher, helpers
from openpilot.sunnypilot.models import manager as manager_module
from openpilot.sunnypilot.models.fetcher import ModelParser


class FakeParams(dict):
  def put(self, key, value, block=False):
    self[key] = value

  def remove(self, key):
    self.pop(key, None)


def bundle(ref):
  return {"short_name": ref, "display_name": ref, "ref": ref, "index": 1, "generation": "12", "environment": "development",
          "runner": "tinygrad", "is_big": True, "minimum_selector_version": str(helpers.REQUIRED_JSON_VERSION), "models": []}


@pytest.fixture
def params(tmp_path, monkeypatch):
  (tmp_path / "evpilot_models_Chestnut.json").write_text(json.dumps({"bundles": [bundle("ours-1"), bundle("ours-2")]}))
  monkeypatch.setattr(fetcher, "EVPILOT_MODELS_DIR", tmp_path)
  return FakeParams()


def test_only_our_models_ask(params):
  assert evpilot_terms.needs_acceptance(params, "ours-1")
  assert not evpilot_terms.needs_acceptance(params, "sunnypilot-model")


def test_accepting_one_model_doesnt_accept_the_next(params):
  evpilot_terms.accept(params, "ours-1")
  assert not evpilot_terms.needs_acceptance(params, "ours-1")
  assert evpilot_terms.needs_acceptance(params, "ours-2")
  evpilot_terms.accept(params, "ours-2")
  assert not evpilot_terms.needs_acceptance(params, "ours-1")


def test_new_terms_ask_again(params, monkeypatch):
  evpilot_terms.accept(params, "ours-1")
  monkeypatch.setattr(evpilot_terms, "TERMS_VERSION", evpilot_terms.TERMS_VERSION + 1)
  assert evpilot_terms.needs_acceptance(params, "ours-1")


@pytest.mark.parametrize("value", [None, b"0", {}, [], {"version": evpilot_terms.TERMS_VERSION}, {"version": evpilot_terms.TERMS_VERSION, "refs": None}])
def test_unreadable_value_is_not_acceptance(params, value):
  params[evpilot_terms.TERMS_PARAM] = value
  assert evpilot_terms.needs_acceptance(params, "ours-1")


@pytest.mark.parametrize("ref, accepted, downloads", [("ours-1", False, False), ("ours-1", True, True), ("sunnypilot-model", False, True)])
def test_manager_refuses_a_model_that_wasnt_accepted(params, ref, accepted, downloads):
  if accepted:
    evpilot_terms.accept(params, ref)
  with mock.patch.multiple(manager_module, Params=lambda: params, messaging=mock.MagicMock(), ModelFetcher=mock.MagicMock(),
                           get_active_bundle=mock.MagicMock(return_value=None)):
    manager = manager_module.ModelManagerSP()
  manager.source_models = {"qcom": [], "chestnut": ModelParser.parse_models({"bundles": [bundle(ref)]})}
  manager.download = mock.MagicMock()
  params["ModelManager_DownloadRef"] = ref
  manager._process_download_requests()
  assert manager.download.called == downloads
  assert "ModelManager_DownloadRef" not in params  # a refused request doesn't stay queued
