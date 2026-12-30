import asyncio
import json
import logging
from typing import Any

import capnp
import os
import time

from opendbc.car.structs import car
from openpilot.cereal import messaging
from openpilot.common.params import Params
from openpilot.sunnypilot.selfdrive.controls.lib.lane_centering import LaneCentering, get_lane_centering
from openpilot.system.webrtc import opview_slim
from openpilot.system.webrtc.opview_nav import nav_destination
from openpilot.selfdrive.navigation.rivian_vehicle import LIVE_FILE, read_live

# Rivian power split (RiView's TRUCK/SUV page): 0x1E0 on the car bus carries two torque-like values, rear in bytes 4-5 and
# front in bytes 6-7 (big-endian), about this much at zero torque and rising with drive torque. Undocumented: worked out
# from route c17ea97dc5472650/00000047 (quad motor); which is front is a best guess (front takes more regen).
POWER_SPLIT_ADDR = 0x1E0
POWER_SPLIT_ZERO = 30150
POWER_SPLIT_GAP_S = 0.1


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


def power_split(can_msgs: Any) -> dict[str, int] | None:
  """{front, rear} relative to zero torque from a can message's frames, or None when 0x1E0 isn't in them"""
  for c in can_msgs:
    if c.address == POWER_SPLIT_ADDR and c.src == 0 and len(c.dat) >= 8:
      d = c.dat
      return {"front": ((d[6] << 8) | d[7]) - POWER_SPLIT_ZERO, "rear": ((d[4] << 8) | d[5]) - POWER_SPLIT_ZERO}
  return None


def outside_temp(can_msgs: Any) -> int | None:
  """the outside air temperature in °C from a can message's frames, or None when 0x315 isn't in them"""
  for c in can_msgs:
    if c.address == AMBIENT_ADDR and c.src == 0 and len(c.dat) >= 2:
      t = c.dat[1] - 256 if c.dat[1] > 127 else c.dat[1]
      return t if -60 <= t <= 100 else None
  return None


class CerealOutgoingMessageProxy:
  def __init__(self, services: list[str], enabled: bool = True, raw: bool = False, opview: bool = False):
    self.logger = logging.getLogger("webrtcd")
    self.services = list(services)
    self.raw = raw
    if raw:
      self.socks = [messaging.sub_sock(s) for s in self.services]
    else:
      self.sm = messaging.SubMaster(self.services)
    self.channels = []
    self._enabled = enabled
    self.opview = opview  # slim each service (opview_slim.py) and also send the settings the app can't see
    self.params = Params()
    self._last_sent: dict[str, float] = {}
    self._car: dict[str, Any] | None = None
    self._live_mtime: float | None = None
    self._can = messaging.sub_sock("can", conflate=True) if opview else None  # only the newest, for the power split
    self._outside: tuple[int, float] | None = None  # the outside temperature from CAN, and when (monotonic)
    # the panda's supply voltage and current, for RiView's POWER where deviceState has no power draw
    self._periph = messaging.sub_sock("peripheralState", conflate=True) if opview else None
    self._supply: tuple[int, int] | None = None

  def add_channel(self, channel):
    self.channels.append(channel)

  def enable(self, enable: bool):
    self._enabled = enable

  def to_json(self, msg_content: Any):
    if isinstance(msg_content, capnp._DynamicStructReader):
      msg_dict = msg_content.to_dict()
    elif isinstance(msg_content, capnp._DynamicListReader):
      msg_dict = [self.to_json(msg) for msg in msg_content]
    elif isinstance(msg_content, bytes):
      msg_dict = msg_content.decode()
    else:
      msg_dict = msg_content

    return msg_dict

  def _send(self, service: str, data, mono_time: int, valid: bool = True):
    encoded_msg = json.dumps({"type": service, "logMonoTime": mono_time, "valid": valid, "data": data}).encode()
    for channel in self.channels:
      if channel.is_open():
        channel.send(encoded_msg)

  def _opview_params(self) -> dict[str, Any]:
    if self._car is None and (cp_bytes := self.params.get("CarParamsPersistent")):  # carParams is only published every ~50 s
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

  def update_raw(self):
    for sock in self.socks:
      for dat in messaging.drain_sock_raw(sock):
        for channel in self.channels:
          if channel.is_open() and len(dat) <= channel.max_message_size():
            channel.send(dat)

  def update(self):
    if self.raw:
      self.update_raw()
      return

    # this is blocking in async context...
    self.sm.update(0)
    now = time.monotonic()
    for service, updated in self.sm.updated.items():
      if not updated:
        continue
      if self.opview:
        if now - self._last_sent.get(service, 0.) < opview_slim.min_gap_s(service):
          continue
        self._last_sent[service] = now
        msg_dict = opview_slim.slim(service, self.sm[service])
        if service == "deviceState":
          msg_dict["powerDrawW"] = self._power_w(self.sm[service])
      else:
        msg_dict = self.to_json(self.sm[service])
      self._send(service, msg_dict, self.sm.logMonoTime[service], self.sm.valid[service])

    if self.opview and now - self._last_sent.get("opviewParams", 0.) >= 1.:
      self._last_sent["opviewParams"] = now
      self._send("opviewParams", self._opview_params(), time.monotonic_ns())
      self._send_rivian_state()

    if self._can is not None and (self._car or {}).get("CarBrand") == "rivian" and \
       now - self._last_sent.get("powerSplit", 0.) >= POWER_SPLIT_GAP_S:
      self._last_sent["powerSplit"] = now
      msg = messaging.recv_sock(self._can)
      split = power_split(msg.can) if msg is not None else None
      if split is not None:
        self._send("powerSplit", split, msg.logMonoTime)
      t = outside_temp(msg.can) if msg is not None else None
      if t is not None:
        self._outside = (t, now)

  def _power_w(self, ds: Any) -> float | None:
    if self._periph is not None and (p := messaging.recv_sock(self._periph)) is not None:
      self._supply = (p.peripheralState.voltage, p.peripheralState.current)
    mv, ma = self._supply if self._supply is not None else (None, None)
    return device_power_w(ds.powerDrawW, ds.somPowerDrawW, mv, ma)

  def _send_rivian_state(self):
    """rivian_bridge's vehicle data (rivian_vehicle.py) when it has changed, with its age by the comma's clock"""
    try:
      mtime = os.path.getmtime(LIVE_FILE)
    except OSError:
      return
    if mtime == self._live_mtime:
      return
    data = read_live()
    if data is None:
      return
    self._live_mtime = mtime
    if self._outside is not None and time.monotonic() - self._outside[1] < AMBIENT_FRESH_S:
      data["outsideC"] = self._outside[0]
    at = data.get("at")
    # the bridge stamps its frames with the epoch time, so the age is taken on that clock
    data["ageS"] = round(max(time.time() - at, 0.0), 1) if isinstance(at, (int, float)) else None  # noqa: TID251
    self._send("rivianState", data, time.monotonic_ns())

  async def run(self):
    while True:
      if not self._enabled:
        await asyncio.sleep(0.01)
        continue
      try:
        self.update()
      except Exception:
        self.logger.exception("Cereal outgoing proxy failure")
      await asyncio.sleep(0.01)


class CerealIncomingMessageProxy:
  def __init__(self, pm: messaging.PubMaster):
    self.pm = pm

  def send(self, message: bytes | str):
    msg_json = json.loads(message)
    msg_type, msg_data = msg_json["type"], msg_json["data"]
    size = None
    if not isinstance(msg_data, dict):
      size = len(msg_data)

    msg = messaging.new_message(msg_type, size=size)
    setattr(msg, msg_type, msg_data)
    self.pm.send(msg_type, msg)


class DynamicPubMaster(messaging.PubMaster):
  def __init__(self, *args, **kwargs):
    super().__init__(*args, **kwargs)
    self.lock = asyncio.Lock()

  async def add_services_if_needed(self, services):
    async with self.lock:
      for service in services:
        if service not in self.sock:
          self.sock[service] = messaging.pub_sock(service)
