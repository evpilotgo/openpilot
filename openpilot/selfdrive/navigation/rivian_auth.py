"""Rivian sign-in (email, password, 2FA code) and the saved session on the comma.

Used by the Developer menu items (selfdrive/ui/widgets/rivian_login.py and
selfdrive/ui/mici/widgets/rivian_login.py) and by the SSH fallback (rivian_setup.py).
No openpilot imports, only requests.

Only Rivian's session token is saved, in /data/rivian/session.json (mode 600). The
password and the 2FA code are never written anywhere.
"""

from __future__ import annotations

import hashlib
import json
import os
import time
from dataclasses import dataclass
from typing import Any

import requests

from openpilot.selfdrive.navigation.rivian_feed import (
  BASE_HEADERS, GRAPHQL_GATEWAY, RIVIAN_DIR, SESSION_FILE, STATUS_FILE,
)

HTTP_TIMEOUT = 20

_MFA_FIELDS = ("{ __typename ... on MfaEmailChannel { mfaId default email } " +
               "... on MfaPhoneChannel { mfaId default phone } }")
LOGIN = ("mutation Login($email: String!, $password: String!) { login(email: $email, password: $password) { " +
         "__typename ... on MobileLoginResponse { userSessionToken } " +
         f"... on MobileMFALoginResponse {{ otpToken targetChannel {_MFA_FIELDS} }} }} }}")
OTP_LOGIN = ("mutation LoginWithOTP($email: String!, $otpCode: String!, $otpToken: String!) { " +
             "FIELD(email: $email, otpCode: $otpCode, otpToken: $otpToken) { __typename " +
             "... on MobileLoginResponse { userSessionToken } } }")
CSRF = "mutation CreateCSRFToken { createCsrfToken { __typename csrfToken appSessionToken } }"
VEHICLES = "query getUserInfo { currentUser { __typename id vehicles { id name } } }"

FRIENDLY = {
  "RATE_LIMIT": "Rivian is limiting sign-ins right now. Wait a few minutes and try again.",
  "SESSION_MANAGER_ERROR": "Rivian has paused sign-ins for this account. Try again later, or sign in once in the Rivian app.",
  "INVALID_OTP": "That code didn't work. Check it and try again.",
  "OTP_TOKEN_EXPIRED": "The code expired. Start the sign-in again.",
  "UNAUTHENTICATED": "Rivian didn't accept that email and password.",
  "BAD_USER_INPUT": "Rivian didn't accept that email and password.",
  "BAD_CURRENT_PASSWORD": "Rivian didn't accept that email and password.",
  "SESSION_EXPIRED": "Rivian signed the comma out. Sign out here, then sign in again.",
}


class RivianError(Exception):
  def __init__(self, code: str | None, detail: str = "") -> None:
    super().__init__(f"{code or 'error'} {detail}".strip())
    self.code = code
    self.reason = detail

  @property
  def friendly(self) -> str:
    return (FRIENDLY.get(self.reason) or
            FRIENDLY.get(self.code or "") or
            "Rivian refused the sign-in. Try again in a few minutes.")


def friendly_error(err: Exception) -> str:
  if isinstance(err, RivianError):
    return err.friendly
  if isinstance(err, requests.Timeout):
    return "Rivian didn't answer in time. Check the comma's internet and try again."
  if isinstance(err, requests.RequestException):
    return "Couldn't reach Rivian. Check the comma's internet and try again."
  return "Something went wrong signing in to Rivian."


def can_retry_otp(err: Exception) -> bool:
  """True when the existing otpToken can still be retried without starting sign-in over."""
  if isinstance(err, requests.RequestException):
    return True
  if isinstance(err, RivianError):
    return err.reason in ("INVALID_OTP", "RATE_LIMIT") or (
      not err.reason and err.code in ("INVALID_OTP", "RATE_LIMIT"))
  return False


@dataclass
class LoginStep:
  token: str | None = None          # signed in, no 2FA asked
  otp_needed: bool = False
  otp_sent_to: str = ""             # masked email or phone Rivian shows, for the prompt


@dataclass
class Vehicle:
  id: str
  name: str


class RivianLogin:
  """One sign-in attempt. Call start(), then verify() if otp_needed, then vehicles()."""

  def __init__(self, http: Any = None) -> None:
    self._http = http or requests.Session()
    self._headers = dict(BASE_HEADERS)
    self._email = ""
    self._otp_token = ""

  def _gql(self, op: str, query: str, variables: dict[str, Any] | None = None,
           headers: dict[str, str] | None = None) -> dict[str, Any]:
    r = self._http.post(GRAPHQL_GATEWAY, headers=headers or self._headers, timeout=HTTP_TIMEOUT,
                        json={"operationName": op, "query": query, "variables": variables})
    try:
      body = r.json()
    except ValueError:
      if r.status_code == 429:
        raise RivianError("RATE_LIMIT") from None
      raise RivianError(None, f"HTTP {r.status_code}") from None
    if not isinstance(body, dict):
      raise RivianError(None, f"HTTP {r.status_code}")
    if errors := body.get("errors"):
      first = errors[0] if isinstance(errors, list) and errors and isinstance(errors[0], dict) else {}
      ext = first.get("extensions") or {}
      raise RivianError(ext.get("code"), ext.get("reason") or "")
    if r.status_code >= 400:
      if r.status_code == 429:
        raise RivianError("RATE_LIMIT")
      if r.status_code in (401, 403):
        raise RivianError("UNAUTHENTICATED")
      raise RivianError(None, f"HTTP {r.status_code}")
    return body.get("data") or {}

  def start(self, email: str, password: str) -> LoginStep:
    try:
      tokens = self._gql("CreateCSRFToken", CSRF).get("createCsrfToken") or {}
      if tokens.get("csrfToken"):
        self._headers["Csrf-Token"] = tokens["csrfToken"]
      if tokens.get("appSessionToken"):
        self._headers["A-Sess"] = tokens["appSessionToken"]
    except RivianError as err:
      if err.code != "GRAPHQL_VALIDATION_FAILED":   # newer gateways dropped it; harmless
        raise

    self._email = email.strip()
    result = self._gql("Login", LOGIN, {"email": self._email, "password": password}).get("login") or {}
    if token := result.get("userSessionToken"):
      return LoginStep(token=token)
    if otp := result.get("otpToken"):
      self._otp_token = otp
      ch = result.get("targetChannel") or {}
      return LoginStep(otp_needed=True, otp_sent_to=ch.get("email") or ch.get("phone") or "")
    raise RivianError(None, "no token in reply")

  def verify(self, code: str) -> str:
    if not self._otp_token:
      raise RivianError("OTP_TOKEN_EXPIRED")
    variables = {"email": self._email, "otpCode": code.strip().replace(" ", ""), "otpToken": self._otp_token}
    for field in ("loginWithOTP", "loginWithOTPV2"):
      try:
        data = self._gql("LoginWithOTP", OTP_LOGIN.replace("FIELD", field), variables)
      except RivianError as err:
        if err.code == "GRAPHQL_VALIDATION_FAILED" and field == "loginWithOTP":
          continue   # older field gone; the code wasn't used, so try the newer one
        if err.code in ("BAD_USER_INPUT", "UNAUTHENTICATED") and err.reason not in FRIENDLY:
          otp_code = "OTP_TOKEN_EXPIRED" if "EXPIRED" in (err.reason or "").upper() else "INVALID_OTP"
          raise RivianError(otp_code) from None
        raise
      if token := (data.get(field) or {}).get("userSessionToken"):
        return token
      break
    raise RivianError("INVALID_OTP")

  def vehicles(self, token: str) -> list[Vehicle]:
    user = self._gql("getUserInfo", VEHICLES, headers={**self._headers, "U-Sess": token}).get("currentUser") or {}
    return [Vehicle(v["id"], v.get("name") or "Rivian") for v in user.get("vehicles") or [] if v.get("id")]


def save_session(token: str, vehicle: Vehicle) -> None:
  os.makedirs(RIVIAN_DIR, mode=0o700, exist_ok=True)
  os.chmod(RIVIAN_DIR, 0o700)
  tmp = SESSION_FILE + ".tmp"
  fd = os.open(tmp, os.O_WRONLY | os.O_CREAT | os.O_TRUNC, 0o600)
  with os.fdopen(fd, "w") as f:
    json.dump({"user_session_token": token, "vehicle_id": vehicle.id,
               "vehicle_name": vehicle.name, "created_at": time.time()}, f)  # noqa: TID251 - wall-clock date shown to the user
  os.replace(tmp, SESSION_FILE)
  _remove(STATUS_FILE)   # forget an old "signed out" mark


def _read_session() -> dict[str, Any]:
  try:
    with open(SESSION_FILE) as f:
      return json.load(f)
  except (OSError, ValueError):
    return {}


def account_vehicles(http: Any = None) -> list[Vehicle]:
  """Vehicles on the signed-in account, using the saved session (no password needed)."""
  token = _read_session().get("user_session_token")
  if not token:
    raise RivianError("SESSION_EXPIRED")
  try:
    return RivianLogin(http).vehicles(token)
  except RivianError as err:
    if err.code == "UNAUTHENTICATED":
      raise RivianError("SESSION_EXPIRED") from None
    raise


def set_vehicle(vehicle: Vehicle) -> None:
  """Switch which vehicle the comma follows. Takes effect the next time the car turns on."""
  sess = _read_session()
  if not sess.get("user_session_token"):
    raise RivianError("SESSION_EXPIRED")
  sess.update(vehicle_id=vehicle.id, vehicle_name=vehicle.name)
  tmp = SESSION_FILE + ".tmp"
  fd = os.open(tmp, os.O_WRONLY | os.O_CREAT | os.O_TRUNC, 0o600)
  with os.fdopen(fd, "w") as f:
    json.dump(sess, f)
  os.replace(tmp, SESSION_FILE)


def sign_out() -> None:
  _remove(SESSION_FILE)
  _remove(STATUS_FILE)


def _remove(path: str) -> None:
  try:
    os.remove(path)
  except OSError:
    pass


def summary() -> dict[str, Any]:
  """What the Developer menu shows. Holds no token."""
  try:
    with open(SESSION_FILE) as f:
      sess = json.load(f)
  except (OSError, ValueError):
    return {"signed_in": False}
  token = sess.get("user_session_token")
  if not token or not sess.get("vehicle_id"):
    return {"signed_in": False}
  try:
    with open(STATUS_FILE) as f:
      status = json.load(f)
  except (OSError, ValueError):
    status = {}
  tid = hashlib.sha256(token.encode()).hexdigest()[:12]
  signed_out_tok = status.get("signed_out_token")
  signed_out = status.get("state") == "signed_out" and (not signed_out_tok or signed_out_tok == tid)
  return {"signed_in": True, "vehicle_name": sess.get("vehicle_name") or "Rivian", "vehicle_id": sess.get("vehicle_id"),
          "signed_out_by_rivian": signed_out,
          "state": status.get("state"), "trip": status.get("trip"),
          "last_frame_at": status.get("last_frame_at"), "updated_at": status.get("updated_at")}
