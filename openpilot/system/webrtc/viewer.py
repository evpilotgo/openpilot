"""EVPilot: lets the UI know that RiView is receiving video right now (Evie Mode on the comma four).

A session can stay open for a long time after the Wi-Fi drops, so an open session isn't enough. The viewer's WebRTC
receiver reports carry the highest video packet it has seen: while that number moves, someone is getting the picture.
The heartbeat is a file in /dev/shm with a monotonic time, so a crash of webrtcd simply lets it expire.
"""
import asyncio
import os
import time
from collections.abc import Callable
from typing import Any

VIEWER_FILE = "/dev/shm/riview_viewer"
HEARTBEAT_INTERVAL = 0.5  # s
REPORT_TIMEOUT = 4.0      # s without a new packet reported before the viewer counts as gone
HEARTBEAT_MAX_AGE = 2.0   # s


class ViewerHeartbeat:
  def __init__(self, get_stats: Callable[[], dict[Any, Any]], video_enabled: Callable[[], bool], path: str = VIEWER_FILE):
    self._get_stats = get_stats
    self._video_enabled = video_enabled
    self._path = path
    self._last_packet: tuple | None = None
    self._last_packet_time = float('-inf')

  def watching(self, now: float) -> bool:
    packet = tuple(sorted((str(k), report.highest_seq_no) for k, report in self._get_stats().items() if report is not None))
    if packet and packet != self._last_packet:
      # the first report only sets the baseline
      if self._last_packet is not None:
        self._last_packet_time = now
      self._last_packet = packet
    return self._video_enabled() and now - self._last_packet_time < REPORT_TIMEOUT

  def beat(self, now: float) -> None:
    if self.watching(now):
      tmp = f"{self._path}.tmp"
      with open(tmp, "w") as f:
        f.write(str(now))
      os.replace(tmp, self._path)

  async def run(self) -> None:
    while True:
      self.beat(time.monotonic())
      await asyncio.sleep(HEARTBEAT_INTERVAL)


def viewer_watching(now: float, path: str = VIEWER_FILE) -> bool:
  try:
    with open(path) as f:
      return 0 <= now - float(f.read()) < HEARTBEAT_MAX_AGE
  except (OSError, ValueError):
    return False
