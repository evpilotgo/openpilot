import json
import re
from pathlib import Path

import pytest

from openpilot.sunnypilot.models import fetcher
from openpilot.sunnypilot.models.fetcher import ModelParser, with_local_bundles

def bundle(short, ref, file_name="x.pkl", selector="21"):
  return {"short_name": short, "display_name": short, "ref": ref, "index": 1, "generation": "12", "environment": "development",
          "runner": "tinygrad", "is_20hz": True, "is_big": True, "minimum_selector_version": selector,
          "models": [{"type": "chunked", "artifact": {"file_name": file_name, "download_uri": {"url": "file:///x", "sha256": "ab"}}}]}


@pytest.fixture
def local_dir(tmp_path, monkeypatch):
  monkeypatch.setattr(fetcher, "LOCAL_MODELS_DIR", tmp_path)
  (tmp_path / "evpilot").mkdir()
  monkeypatch.setattr(fetcher, "EVPILOT_MODELS_DIR", tmp_path / "evpilot")
  return tmp_path


def test_no_local_file_keeps_catalog(local_dir):
  catalog = ModelParser.parse_models({"bundles": [bundle("FTM", "r1")]})
  assert [b.internalName for b in with_local_bundles(catalog, "_Chestnut")] == ["FTM"]


def test_local_bundle_listed_after_catalog(local_dir):
  (local_dir / "local_models_Chestnut.json").write_text(json.dumps({"bundles": [bundle("RUN17", "local-1", "run17.pkl")]}))
  catalog = ModelParser.parse_models({"bundles": [bundle("FTM", "r1")]})
  out = with_local_bundles(catalog, "_Chestnut")
  assert [b.internalName for b in out] == ["FTM", "RUN17"]
  assert out[1].models[0].artifact.fileName == "run17.pkl"
  # the small-model list doesn't see the Chestnut file
  assert [b.internalName for b in with_local_bundles(catalog, "")] == ["FTM"]


def test_local_bundle_cannot_shadow_catalog(local_dir):
  (local_dir / "local_models_Chestnut.json").write_text(json.dumps({"bundles": [bundle("FTM", "other"), bundle("X", "r1")]}))
  catalog = ModelParser.parse_models({"bundles": [bundle("FTM", "r1")]})
  assert [b.internalName for b in with_local_bundles(catalog, "_Chestnut")] == ["FTM"]


def test_broken_or_incompatible_local_file_is_ignored(local_dir):
  (local_dir / "local_models_Chestnut.json").write_text("{not json")
  assert with_local_bundles([], "_Chestnut") == []
  (local_dir / "local_models_Chestnut.json").write_text(json.dumps({"bundles": [bundle("OLD", "l", selector="20")]}))
  assert with_local_bundles([], "_Chestnut") == []


def test_evpilot_models_between_catalog_and_local(local_dir):
  (local_dir / "evpilot/evpilot_models_Chestnut.json").write_text(json.dumps({"bundles": [bundle("LRVF", "local-1"), bundle("FTM", "x")]}))
  (local_dir / "local_models_Chestnut.json").write_text(json.dumps({"bundles": [bundle("RVF", "local-1"), bundle("RUN17", "local-2")]}))
  catalog = ModelParser.parse_models({"bundles": [bundle("FTM", "r1")]})
  # the same model compiled here (same ref) is listed once
  assert [b.internalName for b in with_local_bundles(catalog, "_Chestnut")] == ["FTM", "LRVF", "RUN17"]
  assert [b.internalName for b in with_local_bundles(catalog, "")] == ["FTM"]


def test_published_evpilot_list_is_valid():
  path = Path(fetcher.__file__).parent / "evpilot_models_Chestnut.json"
  bundles = json.loads(path.read_text())["bundles"]
  assert len(ModelParser.parse_models({"bundles": bundles})) == len(bundles)  # none dropped by the selector version
  for key in ("ref", "short_name"):
    assert len({b[key] for b in bundles}) == len(bundles)
  for b in bundles:
    assert b["is_big"] and b["overrides"]["folder"] == "EVPilot Models"
    for m in b["models"]:
      uri = m["artifact"]["download_uri"]
      assert uri["url"].startswith("https://") and re.fullmatch(r"[0-9a-f]{64}", uri["sha256"])
