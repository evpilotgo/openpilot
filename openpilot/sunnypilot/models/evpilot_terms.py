"""
EVPilot: the terms a driver accepts before one of our own models can be downloaded.

Asked once per model on each comma. Raise TERMS_VERSION when the meaning of the text changes, and everyone is asked again.
Both screens show the text, and the model manager doesn't download a model that wasn't accepted, however it was requested.
A request from the sunnylink dashboard waits in ModelManager_DownloadRef while the comma asks (ui/sunnypilot/model_terms_prompt.py).
A model that is already on the comma can be picked from the dashboard without asking.
"""
import os

from openpilot.common.hardware.hw import Paths
from openpilot.common.params import Params
from openpilot.sunnypilot.models.fetcher import ModelFetcher, is_evpilot_model, load_evpilot_bundles

TERMS_PARAM = "EVPilotModelTerms"  # {"version": int, "refs": [accepted model refs]}
TERMS_VERSION = 1

# the comma four shows one card per sentence, and a card fits about 60 characters
TERMS = "This is an experimental model. Use it at your own risk. Keep your hands ready and always be prepared to take over."


def _accepted_refs(params: Params) -> list[str]:
  accepted = params.get(TERMS_PARAM)
  if not isinstance(accepted, dict) or accepted.get("version") != TERMS_VERSION:
    return []
  refs = accepted.get("refs")
  return refs if isinstance(refs, list) else []


def needs_acceptance(params: Params, ref: str) -> bool:
  return is_evpilot_model(ref) and ref not in _accepted_refs(params)


def accept(params: Params, ref: str) -> None:
  refs = [r for r in _accepted_refs(params) if r != ref] + [ref]
  # blocking: the manager must see it before the download request that follows
  params.put(TERMS_PARAM, {"version": TERMS_VERSION, "refs": refs}, block=True)


def downloaded_files(ref: str) -> list[str]:
  """the model's files if all of them are on this comma, else nothing. Names only, the manager checks the contents"""
  for _, suffix in ModelFetcher.MODEL_SOURCES.values():
    for bundle in load_evpilot_bundles(suffix):
      if bundle.ref == ref:
        files = [os.path.join(Paths.model_root(), m.artifact.fileName) for m in bundle.models if m.artifact.fileName]
        done = all(os.path.isfile(f) and not os.path.isfile(f"{f}.download") for f in files)  # .download: only part of it
        return files if done else []
  return []


def waiting_for_driver(params: Params) -> str | None:
  """the requested model that can't be downloaded before the driver accepts its terms"""
  ref = params.get("ModelManager_DownloadRef")
  if ref and needs_acceptance(params, ref) and not downloaded_files(ref):
    return ref
  return None
