"""
EVPilot: the terms a driver accepts before one of our own models (evpilot_models*.json) can be downloaded.

Asked once per model on each comma. Raise TERMS_VERSION when the meaning of the text changes, and everyone is asked again.
Both screens show the text, and the model manager refuses a model that wasn't accepted, however the download was requested.
"""
from openpilot.common.params import Params
from openpilot.sunnypilot.models.fetcher import ModelFetcher, load_evpilot_bundles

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
  if not any(b.ref == ref for _, suffix in ModelFetcher.MODEL_SOURCES.values() for b in load_evpilot_bundles(suffix)):
    return False
  return ref not in _accepted_refs(params)


def accept(params: Params, ref: str) -> None:
  refs = [r for r in _accepted_refs(params) if r != ref] + [ref]
  # blocking: the manager must see it before the download request that follows
  params.put(TERMS_PARAM, {"version": TERMS_VERSION, "refs": refs}, block=True)
