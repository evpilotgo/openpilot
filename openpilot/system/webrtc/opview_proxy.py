"""What RiView gets over the data channel: each service slimmed (opview_slim.py) and at its own rate, plus what the app can't
read from the comma's messages: settings, the power split and outside temperature from CAN, and Rivian's vehicle data."""
import json
import os
import time
from typing import Any

from opendbc.car.structs import car
from openpilot.cereal import messaging
from openpilot.common.params import Params
from openpilot.selfdrive.navigation.rivian_vehicle import LIVE_FILE, read_live
from openpilot.sunnypilot.selfdrive.controls.lib.lane_centering import LaneCentering, get_lane_centering
from openpilot.system.webrtc import opview_slim
from openpilot.system.webrtc.device.messaging import CerealOutgoingMessageProxy
from openpilot.system.webrtc.opview_nav import nav_destination

PARAMS_GAP_S = 1.0
CAN_GAP_S = 0.1

# Rivian power split (RiView's TRUCK/SUV page): 0x1E0 on the car bus carries two torque-like values, rear in bytes 4-5 and
# front in bytes 6-7 (big-endian), about this much at zero torque and rising with drive torque. Undocumented: worked out
# from route c17ea97dc5472650/00000047 (quad motor); which is front is a best guess (front takes more regen).
POWER_SPLIT_ADDR = 0x1E0
POWER_SPLIT_ZERO = 30150

# the outside air temperature (BCM_Status 0x315, BCM_AmbientAirTemperature: byte 1, signed, 1 °C) on the car bus, 10 a
# second. Rivian's cloud leaves exterior_temperature out (it's optional there), so RiView's OUTSIDE comes from here
AMBIENT_ADDR = 0x315
AMBIENT_FRESH_S = 30.0


def device_power_w(power_draw_w: float, som_w: float, periph_mv: int | None, periph_ma: int | None) -> float | None:
  """What the comma draws, in watts, for RiView's POWER. deviceState.powerDrawW is 0 on a comma four (mici: route
  c17ea97dc5472650/0000004d), so: its supply as the panda measures it (peripheralState, about 14.0 V x 0.65 A = 9 W
  there); failing that the compute module alone (somPowerDrawW, about 5.5 W); None when nothing measures it."""
  if power_draw_w > 0.05:
    return round(power_draw_w, 1)
  if periph_mv is not None and periph_ma is not None and periph_mv > 5000 and periph_ma > 0:
    return round(periph_mv * periph_ma / 1e6, 1)
  if som_w > 0.05:
    return round(som_w, 1)
  return None


def _car_frame(can_msgs: Any, addr: int, min_len: int) -> bytes | None:
  return next((c.dat for c in can_msgs if c.address == addr and c.src == 0 and len(c.dat) >= min_len), None)


def power_split(can_msgs: Any) -> dict[str, int] | None:
  """{front, rear} relative to zero torque from a can message's frames, or None when 0x1E0 isn't in them"""
  dat = _car_frame(can_msgs, POWER_SPLIT_ADDR, 8)
  if dat is None:
    return None
  return {"front": int.from_bytes(dat[6:8], "big") - POWER_SPLIT_ZERO, "rear": int.from_bytes(dat[4:6], "big") - POWER_SPLIT_ZERO}


def outside_temp(can_msgs: Any) -> int | None:
  """the outside air temperature in °C from a can message's frames, or None when 0x315 isn't in them"""
  dat = _car_frame(can_msgs, AMBIENT_ADDR, 2)
  t = int.from_bytes(dat[1:2], "big", signed=True) if dat is not None else None
  return t if t is not None and -60 <= t <= 100 else None


class OpviewMessageProxy(CerealOutgoingMessageProxy):
  def __init__(self, services: list[str], enabled: bool = True, raw: bool = False):
    super().__init__(services, enabled, raw)
    self.params = Params()
    self._last_sent: dict[str, float] = {}
    self._car: dict[str, Any] = {}
    self._live_mtime: float | None = None
    self._can = messaging.sub_sock("can", conflate=True)  # only the newest
    self._outside: tuple[int, float] | None = None  # the outside temperature from CAN, and when (monotonic)
    # the panda's supply voltage and current, for RiView's POWER where deviceState has no power draw
    self._periph = messaging.sub_sock("peripheralState", conflate=True)
    self._supply: tuple[int | None, int | None] = (None, None)

  def update(self):
    if self.raw:
      self.update_raw()
      return

    # this is blocking in async context...
    self.sm.update(0)
    now = time.monotonic()
    for service, updated in self.sm.updated.items():
      if updated and self._due(service, now, opview_slim.min_gap_s(service)):
        data = opview_slim.slim(service, self.sm[service])
        if service == "deviceState":
          data["powerDrawW"] = self._power_w(self.sm[service])
        self._send(service, data, self.sm.logMonoTime[service], self.sm.valid[service])

    if self._due("opviewParams", now, PARAMS_GAP_S):
      self._send("opviewParams", self._opview_params(), time.monotonic_ns())
      self._send_rivian_state()
    if self._car.get("CarBrand") == "rivian" and self._due("powerSplit", now, CAN_GAP_S):
      self._read_can(now)

  def _due(self, name: str, now: float, gap: float) -> bool:
    if now - self._last_sent.get(name, 0.) < gap:
      return False
    self._last_sent[name] = now
    return True

  def _send(self, service: str, data: Any, mono_time: int, valid: bool = True) -> None:
    encoded_msg = json.dumps({"type": service, "logMonoTime": mono_time, "valid": valid, "data": data}).encode()
    for channel in self.channels:
      if channel.is_open():
        channel.send(encoded_msg)

  def _opview_params(self) -> dict[str, Any]:
    if not self._car and (cp_bytes := self.params.get("CarParamsPersistent")):  # carParams is only published every ~50 s
      cp = messaging.log_from_bytes(cp_bytes, car.CarParams)
      # maxLateralAccel: full scale of the torque bar, as on the comma
      self._car = {"CarBrand": cp.brand, "CarFlags": cp.flags, "CarMaxLateralAccel": round(cp.maxLateralAccel, 3)}
      # R1T or R1S, from the VIN's model line (its 4th character), never the VIN itself
      if cp.brand == "rivian":
        self._car["CarModel"] = {"T": "R1T", "S": "R1S"}.get(cp.carVin[3:4], "")
    return {
      **(self._car or {"CarBrand": "", "CarFlags": 0}),
      **{k: self.params.get_bool(k) for k in ("IsMetric", "RoadNameToggle", "TrueVEgoUI", "ShowTurnSignals", "BlindSpot",
                                              "NavigationEnabled")},
      # RiView reads this flag; the setting is now LaneCentering (off / Blendful / Lane Guard)
      "LaneGuardEnabled": get_lane_centering(self.params) == LaneCentering.lane_guard,
      "SpeedLimitMode": int(self.params.get("SpeedLimitMode", return_default=True) or 0),
      "NavDestination": nav_destination(self.params),  # {latitude, longitude} or None
    }

  def _read_can(self, now: float) -> None:
    msg = messaging.recv_sock(self._can)
    if msg is None:
      return
    if (split := power_split(msg.can)) is not None:
      self._send("powerSplit", split, msg.logMonoTime)
    if (t := outside_temp(msg.can)) is not None:
      self._outside = (t, now)

  def _power_w(self, ds: Any) -> float | None:
    if (p := messaging.recv_sock(self._periph)) is not None:
      self._supply = (p.peripheralState.voltage, p.peripheralState.current)
    return device_power_w(ds.powerDrawW, ds.somPowerDrawW, *self._supply)

  def _send_rivian_state(self) -> None:
    """rivian_bridge's vehicle data (rivian_vehicle.py) when it has changed, with its age by the comma's clock"""
    try:
      mtime = os.path.getmtime(LIVE_FILE)
    except OSError:
      return
    if mtime == self._live_mtime or (data := read_live()) is None:
      return
    self._live_mtime = mtime
    if self._outside is not None and time.monotonic() - self._outside[1] < AMBIENT_FRESH_S:
      data["outsideC"] = self._outside[0]
    at = data.get("at")
    # the bridge stamps its frames with the epoch time, so the age is taken on that clock
    data["ageS"] = round(max(time.time() - at, 0.0), 1) if isinstance(at, (int, float)) else None  # noqa: TID251
    self._send("rivianState", data, time.monotonic_ns())
