"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

import json
import os
import re
import time
from pathlib import Path

import requests
from requests.exceptions import (SSLError, RequestException, HTTPError)
from openpilot.common.params import Params
from openpilot.common.swaglog import cloudlog
from openpilot.sunnypilot.models.helpers import is_bundle_version_compatible
from openpilot.cereal import custom


class ModelParser:
  """Handles parsing of model data into cereal objects"""

  @staticmethod
  def _parse_download_uri(download_uri_data) -> custom.ModelManagerSP.DownloadUri:
    download_uri = custom.ModelManagerSP.DownloadUri()
    download_uri.uri = download_uri_data.get("url")
    download_uri.sha256 = download_uri_data.get("sha256")
    return download_uri

  @staticmethod
  def _parse_artifact(artifact_data) -> custom.ModelManagerSP.Artifact:
    artifact = custom.ModelManagerSP.Artifact()
    artifact.fileName = artifact_data.get("file_name")
    artifact.downloadUri = ModelParser._parse_download_uri(artifact_data.get("download_uri", {}))
    return artifact

  @staticmethod
  def _parse_model(model_data) -> custom.ModelManagerSP.Model:
    model = custom.ModelManagerSP.Model()

    model.type = model_data.get("type")
    model.artifact = ModelParser._parse_artifact(model_data.get("artifact", {}))
    return model

  @staticmethod
  def _parse_overrides(overrides_data: dict[str, str]) -> list[custom.ModelManagerSP.Override]:
    overrides = []
    for key, value in overrides_data.items():
      override = custom.ModelManagerSP.Override()
      override.key = key
      override.value = value
      overrides.append(override)
    return overrides

  @staticmethod
  def _parse_bundle(bundle) -> custom.ModelManagerSP.ModelBundle:
    model_bundle = custom.ModelManagerSP.ModelBundle()
    model_bundle.index = int(bundle["index"])
    model_bundle.internalName = bundle["short_name"]
    model_bundle.displayName = bundle["display_name"]
    model_bundle.models = [ModelParser._parse_model(model) for model in bundle.get("models",[])]
    model_bundle.status = 0
    model_bundle.generation = int(bundle["generation"])
    model_bundle.environment = bundle["environment"]
    model_bundle.runner = bundle.get("runner", custom.ModelManagerSP.Runner.snpe)
    model_bundle.is20hz = bundle.get("is_20hz", False)
    model_bundle.minimumSelectorVersion = int(bundle["minimum_selector_version"])
    model_bundle.overrides = ModelParser._parse_overrides(bundle.get("overrides", {}))
    model_bundle.ref = bundle.get("ref")

    return model_bundle

  @staticmethod
  def parse_models(json_data: dict) -> list[custom.ModelManagerSP.ModelBundle]:
    found_bundles = [ModelParser._parse_bundle(bundle) for bundle in json_data.get("bundles", [])]
    return [bundle for bundle in found_bundles if is_bundle_version_compatible(bundle.to_dict())]


# EVPilot: models we publish, ready to download from the picker. The list is hosted (same schema as the catalog), so a new
# model needs no branch update. The last good copy is kept in LOCAL_MODELS_DIR; the one that ships with the branch is only
# used until the first fetch. The manager checks each download against the sha256 in the list.
EVPILOT_MODELS_DIR = Path(__file__).parent
EVPILOT_MODELS_URL = "https://raw.githubusercontent.com/evpilotgo/models/refs/heads/main"
EVPILOT_LISTS = {"chestnut": f"{EVPILOT_MODELS_URL}/evpilot_models_chestnut.json"}

# EVPilot: models compiled on this device (e.g. a fine-tune's ONNX) are listed next to the catalog's.
# One JSON per source, same schema as the catalog ({"bundles": [...]}); write it with add_local_model.py.
LOCAL_MODELS_DIR = Path(os.environ.get("LOCAL_MODELS_DIR", "/data/opft"))


def local_models_path(suffix: str) -> Path:
  return LOCAL_MODELS_DIR / f"local_models{suffix}.json"


def _load_bundles(path: Path) -> list[custom.ModelManagerSP.ModelBundle]:
  if not path.is_file():
    return []
  try:
    return ModelParser.parse_models(json.loads(path.read_text()))
  except Exception as e:
    cloudlog.warning(f"Failed to parse models {path}: {e}")
    return []


def load_local_bundles(suffix: str) -> list[custom.ModelManagerSP.ModelBundle]:
  return _load_bundles(local_models_path(suffix))


def load_evpilot_bundles(suffix: str) -> list[custom.ModelManagerSP.ModelBundle]:
  name = f"evpilot_models{suffix}.json"
  return _load_bundles(LOCAL_MODELS_DIR / name) or _load_bundles(EVPILOT_MODELS_DIR / name)


def _check_evpilot_list(data: dict) -> None:
  """Raises unless every entry can be used. The driver of a model that's missing from the list goes back to the default
  one, so a damaged list must never replace a good one."""
  if len(ModelParser.parse_models(data)) == 0:
    raise ValueError("no usable models")
  for bundle in data["bundles"]:
    if not bundle.get("ref"):
      raise ValueError("model without a ref")
    for model in bundle["models"]:
      artifact, uri = model["artifact"], model["artifact"]["download_uri"]
      if os.path.basename(artifact["file_name"]) != artifact["file_name"] or not uri["url"].startswith("https://") or \
         not re.fullmatch(r"[0-9a-f]{64}", uri["sha256"]):
        raise ValueError(f"bad file for {bundle['short_name']}")


def fetch_evpilot_list(source: str, suffix: str) -> None:
  """Saves the hosted list. On any problem the last good copy stays."""
  if source not in EVPILOT_LISTS:
    return
  try:
    response = requests.get(EVPILOT_LISTS[source], timeout=10)
    response.raise_for_status()
    data = response.json()
    _check_evpilot_list(data)
    path = LOCAL_MODELS_DIR / f"evpilot_models{suffix}.json"
    text = json.dumps(data)
    if path.is_file() and path.read_text() == text:
      return
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_suffix(".tmp")
    with open(tmp, "w") as f:
      f.write(text)
      f.flush()
      os.fsync(f.fileno())
    tmp.replace(path)
  except Exception as e:
    cloudlog.warning(f"EVPilot model list not updated for {source}: {type(e).__name__}: {e}")


def is_evpilot_model(ref: str) -> bool:
  return any(b.ref == ref for _, suffix in ModelFetcher.MODEL_SOURCES.values() for b in load_evpilot_bundles(suffix))


def with_local_bundles(bundles: list[custom.ModelManagerSP.ModelBundle], suffix: str) -> list[custom.ModelManagerSP.ModelBundle]:
  """the catalog's bundles, then EVPilot's, then the local ones, each only if its ref and name aren't used yet"""
  out = list(bundles)
  for extra in (load_evpilot_bundles(suffix), load_local_bundles(suffix)):
    refs = {b.ref for b in out if b.ref}
    names = {b.internalName for b in out}
    out += [b for b in extra if b.ref not in refs and b.internalName not in names]
  return out


class ModelCache:
  """Handles caching of model data to avoid frequent remote fetches"""

  def __init__(self, params: Params, cache_timeout: int = int(3600 * 1e9), suffix: str = ""):
    self.params = params
    self.cache_timeout = cache_timeout
    self._LAST_SYNC_KEY = f"ModelManager_LastSyncTime{suffix}"
    self._CACHE_KEY = f"ModelManager_ModelsCache{suffix}"

  def _is_expired(self) -> bool:
    """Checks if the cache has expired"""
    current_time = int(time.monotonic() * 1e9)
    last_sync = self.params.get(self._LAST_SYNC_KEY) or 0
    return bool(last_sync == 0) or (current_time - last_sync) >= self.cache_timeout

  def get(self) -> tuple[dict, bool]:
    """
    Retrieves cached model data and expiration status atomically.
    Returns: Tuple of (cached_data, is_expired)
    If no cached data exists or on error, returns an empty dict
    """
    try:
      cached_data = self.params.get(self._CACHE_KEY)
      if not cached_data:
        cloudlog.warning("No cached model data available")
        return {}, True
      return cached_data, self._is_expired()
    except Exception as e:
      cloudlog.exception(f"Error retrieving cached model data: {str(e)}")
      return {}, True

  def set(self, data: dict) -> None:
    """Updates the cache with new model data"""
    self.params.put(self._CACHE_KEY, data, block=True)
    self.params.put(self._LAST_SYNC_KEY, int(time.monotonic() * 1e9), block=True)


class ModelFetcher:
  """Handles fetching and caching of model data from remote source"""
  MODEL_URL = "https://raw.githubusercontent.com/sunnypilot/sunnypilot-models/refs/heads/gh-pages/docs/driving_models_v27.json"
  MODEL_URL_CHESTNUT = "https://raw.githubusercontent.com/sunnypilot/sunnypilot-models/refs/heads/gh-pages/docs/driving_models_chestnut_v28.json"

  MODEL_SOURCES = {
    "qcom": (MODEL_URL, ""),
    "chestnut": (MODEL_URL_CHESTNUT, "_Chestnut"),
  }

  def __init__(self, params: Params):
    self.params = params
    self.model_parser = ModelParser()
    self.model_caches = {
      source: ModelCache(params, suffix=suffix)
      for source, (_, suffix) in self.MODEL_SOURCES.items()
    }
    self._refetched: set[str] = set()
    # the sunnylink dashboard loads its lists from these. EVPilot: ours has sunnypilot's Chestnut models and our own
    self.params.put("ModelManager_ActiveJson", {
      "qcom": self.MODEL_URL,
      "chestnut": f"{EVPILOT_MODELS_URL}/{self.MODEL_URL_CHESTNUT.rsplit('/', 1)[1]}",
    }, block=True)

  @staticmethod
  def active_source(chestnut_present: bool) -> str:
    return "chestnut" if chestnut_present else "qcom"

  def _fetch_and_cache_models(self, source: str) -> list[custom.ModelManagerSP.ModelBundle] | None:
    """Fetches fresh model data from remote and updates cache.
    Returns None on transport errors. Raises on 404 and other fatal HTTP errors.
    """
    model_url, suffix = self.MODEL_SOURCES[source]
    try:
      response = requests.get(model_url, timeout=10)

      # Explicitly handle 404 differently
      if response.status_code == 404:
        cloudlog.error(f"Models URL returned 404 Not Found: {model_url}")
        raise HTTPError(f"404 Not Found: {model_url}", response=response)

      # Raise for any other 4xx/5xx
      response.raise_for_status()

      json_data = response.json()
      parsed = self.model_parser.parse_models(json_data)
      if parsed:
        fetch_evpilot_list(source, suffix)  # before the sync time is set, which ends a refresh in the UI
        self.model_caches[source].set(json_data)
        cloudlog.debug(f"Successfully updated models cache for {source}")
      return parsed

    except ConnectionError as e:
      cloudlog.warning(f"DNS/connection error while fetching models: {e}")
    except SSLError as e:
      cloudlog.warning(f"SSL error while fetching models: {e}")
    except RequestException as e:
      cloudlog.warning(f"Request transport error while fetching models: {e}")
    except Exception as e:
      cloudlog.exception(f"Unexpected error fetching models: {e}")

    return None

  @staticmethod
  def _cache_matches_source(source: str, cached_data: dict) -> bool:
    bundles = cached_data.get("bundles", [])
    if source == "chestnut":
      return any(bundle.get("is_big") is True for bundle in bundles)
    return not any(bundle.get("is_big") is True for bundle in bundles)

  def get_bundles_for_source(self, source: str) -> list[custom.ModelManagerSP.ModelBundle]:
    if source not in self.MODEL_SOURCES:
      cloudlog.warning(f"Unknown model source: {source}")
      return []
    return with_local_bundles(self._get_catalog_bundles(source), self.MODEL_SOURCES[source][1])

  def _get_catalog_bundles(self, source: str) -> list[custom.ModelManagerSP.ModelBundle]:
    if source not in self.MODEL_SOURCES:
      cloudlog.warning(f"Unknown model source: {source}")
      return []

    cached_data, is_expired = self.model_caches[source].get()

    if cached_data and not is_expired:
      # a source is refetched over a mismatch at most once per process: if the fresh
      # manifest still mismatches, the URL is authoritative and the cache is trusted
      if self._cache_matches_source(source, cached_data) or source in self._refetched:
        try:
          parsed = self.model_parser.parse_models(cached_data)
        except Exception:
          cloudlog.warning(f"Failed to parse cached models for {source}; refetching", exc_info=True)
        else:
          if parsed:
            cloudlog.debug(f"Using valid cached models data for source {source}")
            return parsed
          # a source-matching cache that yields no valid bundles is stale (e.g. an old
          # manifest version) - do not trust it, refetch so the source is repopulated
          cloudlog.warning(f"Cached models for {source} have no valid bundles; refetching")
      else:
        self._refetched.add(source)
        cloudlog.warning(f"Cached models for {source} not valid; refetching once")

    fetched_bundles = self._fetch_and_cache_models(source)
    if fetched_bundles is not None:
      return fetched_bundles

    if not cached_data:
      cloudlog.warning("Failed to fetch fresh data and no cache available")

    cloudlog.warning("Failed to fetch fresh data. Using expired cache as fallback")
    try:
      return self.model_parser.parse_models(cached_data)
    except Exception:
      return []


def get_cached_bundles(params: Params, source: str) -> list[custom.ModelManagerSP.ModelBundle]:

  if source not in ModelFetcher.MODEL_SOURCES:
    cloudlog.warning(f"Unknown model source: {source}")
    return []
  _, suffix = ModelFetcher.MODEL_SOURCES[source]
  cached_data = params.get(f"ModelManager_ModelsCache{suffix}")
  bundles = []
  if cached_data:
    try:
      bundles = ModelParser.parse_models(cached_data)
    except Exception as e:
      cloudlog.warning(f"Failed to parse cached models for source {source}: {e}")
  return with_local_bundles(bundles, suffix)


if __name__ == "__main__":
  from openpilot.selfdrive.modeld.helpers import chestnut_present
  params = Params()
  model_fetcher = ModelFetcher(params)
  bundles = model_fetcher.get_bundles_for_source(ModelFetcher.active_source(chestnut_present()))
  for bundle in bundles:
    for model in bundle.models:
      model_overrides = {override.key: override.value for override in bundle.overrides}
      print(f"Bundle: {bundle.internalName}, Type: {model.type}, Status: {bundle.status}, Overrides: {model_overrides}")
      print(f"Artifact: {model.artifact.fileName}, Download URI: {model.artifact.downloadUri.uri}")
