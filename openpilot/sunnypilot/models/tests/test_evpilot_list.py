import copy
import json
from types import SimpleNamespace

import pytest
import requests

from openpilot.sunnypilot.models import fetcher
from openpilot.sunnypilot.models.tests.test_evpilot_terms import bundle


def refs():
  return [b.ref for b in fetcher.load_evpilot_bundles("_Chestnut")]


@pytest.fixture
def hosted(tmp_path, monkeypatch):
  """hosted["data"] is what the server has: a dict, or an exception"""
  shipped = tmp_path / "shipped"
  shipped.mkdir()
  (shipped / "evpilot_models_Chestnut.json").write_text(json.dumps({"bundles": [bundle("shipped")]}))
  monkeypatch.setattr(fetcher, "EVPILOT_MODELS_DIR", shipped)
  monkeypatch.setattr(fetcher, "LOCAL_MODELS_DIR", tmp_path / "saved")
  server: dict = {}

  def get(url, timeout):
    assert url == fetcher.EVPILOT_LISTS["chestnut"]
    if isinstance(server["data"], Exception):
      raise server["data"]
    return SimpleNamespace(raise_for_status=lambda: None, json=lambda: server["data"])
  monkeypatch.setattr(fetcher.requests, "get", get)
  return server


def test_hosted_list_replaces_the_shipped_one(hosted):
  assert refs() == ["shipped"]
  hosted["data"] = {"bundles": [bundle("a"), bundle("b")]}
  fetcher.fetch_evpilot_list("chestnut", "_Chestnut")
  assert refs() == ["a", "b"]
  assert fetcher.is_evpilot_model("b") and not fetcher.is_evpilot_model("shipped")  # the terms and Lane Guard follow the list
  hosted["data"] = {"bundles": [bundle("b")]}  # a model we took off
  fetcher.fetch_evpilot_list("chestnut", "_Chestnut")
  assert refs() == ["b"]


def broken(change):
  data = {"bundles": [bundle("ok"), copy.deepcopy(bundle("bad"))]}
  change(data["bundles"][1])
  return data


def artifact(b):
  return b["models"][0]["artifact"]


@pytest.mark.parametrize("bad", [
  requests.ConnectionError(), ValueError("not json"), {}, [], {"bundles": []}, {"bundles": [{}]},
  {"bundles": [{**bundle("a"), "minimum_selector_version": "1"}]},
  broken(lambda b: b.pop("ref")),
  broken(lambda b: artifact(b).update(file_name="../x.pkl")),
  broken(lambda b: artifact(b)["download_uri"].update(sha256="abc")),
  broken(lambda b: artifact(b)["download_uri"].update(url="http://x/a.pkl")),
])
def test_a_bad_list_keeps_the_last_good_one(hosted, bad):
  hosted["data"] = {"bundles": [bundle("good")]}
  fetcher.fetch_evpilot_list("chestnut", "_Chestnut")
  hosted["data"] = bad
  fetcher.fetch_evpilot_list("chestnut", "_Chestnut")
  assert refs() == ["good"]


def test_small_models_have_no_list(hosted):
  hosted["data"] = AssertionError("fetched")
  fetcher.fetch_evpilot_list("qcom", "")
  assert fetcher.load_evpilot_bundles("") == []


def test_dashboard_gets_our_combined_list():
  put = {}
  fetcher.ModelFetcher(SimpleNamespace(put=lambda k, v, block=False: put.update({k: v}), get=lambda k: None))
  urls = put["ModelManager_ActiveJson"]
  assert urls["qcom"] == fetcher.ModelFetcher.MODEL_URL
  # the same version as sunnypilot's, so an older branch keeps getting models it can run
  assert urls["chestnut"].startswith(fetcher.EVPILOT_MODELS_URL)
  assert urls["chestnut"].rsplit("/", 1)[1] == fetcher.ModelFetcher.MODEL_URL_CHESTNUT.rsplit("/", 1)[1]
