from types import SimpleNamespace

from openpilot.system.webrtc.viewer import HEARTBEAT_MAX_AGE, REPORT_TIMEOUT, ViewerHeartbeat, viewer_watching


def make(tmp_path):
  state = SimpleNamespace(seq=None, enabled=True)

  def stats():
    return {} if state.seq is None else {"video": SimpleNamespace(highest_seq_no=state.seq)}

  path = str(tmp_path / "viewer")
  return state, ViewerHeartbeat(stats, lambda: state.enabled, path), path


def test_no_reports_no_viewer(tmp_path):
  _, heartbeat, path = make(tmp_path)
  heartbeat.beat(100.)
  assert not viewer_watching(100., path)


def test_watching_while_packets_arrive(tmp_path):
  state, heartbeat, path = make(tmp_path)
  state.seq = 10
  heartbeat.beat(100.)
  assert not viewer_watching(100., path)  # one report is only the baseline
  state.seq = 20
  heartbeat.beat(101.)
  assert viewer_watching(101., path)


def test_wifi_drops_with_the_session_still_open(tmp_path):
  state, heartbeat, path = make(tmp_path)
  for t, seq in ((100., 10), (101., 20)):
    state.seq = seq
    heartbeat.beat(t)
  t = 101. + REPORT_TIMEOUT
  heartbeat.beat(t)
  assert not viewer_watching(t, path)


def test_expires_when_webrtcd_dies(tmp_path):
  state, heartbeat, path = make(tmp_path)
  for t, seq in ((100., 10), (101., 20)):
    state.seq = seq
    heartbeat.beat(t)
  assert viewer_watching(101. + HEARTBEAT_MAX_AGE / 2, path)
  assert not viewer_watching(101. + HEARTBEAT_MAX_AGE, path)


def test_video_paused_and_bad_files(tmp_path):
  state, heartbeat, path = make(tmp_path)
  state.seq, state.enabled = 10, False
  heartbeat.beat(100.)
  state.seq = 20
  heartbeat.beat(101.)
  assert not viewer_watching(101., path)
  (tmp_path / "viewer").write_text("junk")
  assert not viewer_watching(101., path)
