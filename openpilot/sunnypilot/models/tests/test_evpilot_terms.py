import hashlib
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
          "runner": "tinygrad", "is_big": True, "minimum_selector_version": str(helpers.REQUIRED_JSON_VERSION),
          "models": [{"type": "chunked", "artifact": {"file_name": f"{ref}.pkl", "download_uri": {
            "url": f"https://x/{ref}.pkl", "sha256": hashlib.sha256(b"model").hexdigest()}}}]}


@pytest.fixture
def params(tmp_path, monkeypatch):
  (tmp_path / "evpilot_models_Chestnut.json").write_text(json.dumps({"bundles": [bundle("ours-1"), bundle("ours-2")]}))
  monkeypatch.setattr(fetcher, "EVPILOT_MODELS_DIR", tmp_path)
  monkeypatch.setattr(fetcher, "LOCAL_MODELS_DIR", tmp_path / "saved")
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


@pytest.fixture
def manager(params, tmp_path, monkeypatch):
  models = tmp_path / "models"
  models.mkdir()
  for module in (evpilot_terms, helpers, manager_module):
    monkeypatch.setattr(module.Paths, "model_root", staticmethod(lambda: str(models)))
  with mock.patch.multiple(manager_module, Params=lambda: params, messaging=mock.MagicMock(), ModelFetcher=mock.MagicMock(),
                           get_active_bundle=mock.MagicMock(return_value=None)):
    m = manager_module.ModelManagerSP()
  m.download = mock.MagicMock()
  m.models = models
  return m


def request(manager, ref):
  manager.source_models = {"qcom": [], "chestnut": ModelParser.parse_models({"bundles": [bundle(ref)]})}
  manager.params["ModelManager_DownloadRef"] = ref
  manager._process_download_requests()


def test_a_request_waits_until_the_driver_accepts(params, manager):
  request(manager, "ours-1")
  assert not manager.download.called
  assert evpilot_terms.waiting_for_driver(params) == "ours-1"  # stays queued, so the dashboard shows it as pending
  evpilot_terms.accept(params, "ours-1")
  assert evpilot_terms.waiting_for_driver(params) is None
  manager._process_download_requests()
  assert manager.download.called and "ModelManager_DownloadRef" not in params


def test_other_models_dont_wait(params, manager):
  request(manager, "sunnypilot-model")
  assert manager.download.called and "ModelManager_DownloadRef" not in params


def test_a_downloaded_model_doesnt_ask(params, manager):
  (manager.models / "ours-1.pkl").write_bytes(b"model")
  params["ModelManager_DownloadRef"] = "ours-1"
  assert evpilot_terms.waiting_for_driver(params) is None
  request(manager, "ours-1")
  assert manager.download.called and "ModelManager_DownloadRef" not in params


def test_a_partial_download_asks(params, manager):
  (manager.models / "ours-1.pkl").write_bytes(b"model")
  (manager.models / "ours-1.pkl.download").write_text("{}")
  request(manager, "ours-1")
  assert not manager.download.called and evpilot_terms.waiting_for_driver(params) == "ours-1"


def test_a_damaged_file_asks(params, manager):
  (manager.models / "ours-1.pkl").write_bytes(b"something else")
  request(manager, "ours-1")
  assert not manager.download.called and evpilot_terms.waiting_for_driver(params) == "ours-1"
