from openpilot.system.webrtc.webrtcd import PLAYOUT_DELAY_URI, playout_delay_id, with_playout_delay

OFFER = "\r\n".join([
  "v=0", "m=audio 9 UDP/TLS/RTP/SAVPF 111", "a=mid:0", f"a=extmap:5 {PLAYOUT_DELAY_URI}",
  "m=video 9 UDP/TLS/RTP/SAVPF 96", "a=mid:1", "a=extmap:4 urn:ietf:params:rtp-hdrext:sdes:mid", f"a=extmap:6 {PLAYOUT_DELAY_URI}", "",
])


def test_offered_id():
  assert playout_delay_id(OFFER) == 5  # the first one; a viewer uses one id per uri
  assert playout_delay_id(f"a=extmap:9/recvonly {PLAYOUT_DELAY_URI}") == 9
  assert playout_delay_id("a=extmap:4 urn:ietf:params:rtp-hdrext:sdes:mid") is None


def test_two_byte_ids_are_left_alone():
  assert playout_delay_id(f"a=extmap:15 {PLAYOUT_DELAY_URI}") is None
  assert playout_delay_id(f"a=extmap:0 {PLAYOUT_DELAY_URI}") is None


def test_answer_accepts_it_in_video_sections_only():
  answer = "\r\n".join(["v=0", "m=application 9 UDP/DTLS/SCTP webrtc-datachannel", "a=mid:0",
                        "m=video 9 UDP/TLS/RTP/SAVPF 96", "a=mid:1", "a=sendonly", ""])
  out = with_playout_delay(answer, 6).split("\r\n")
  assert out[out.index("a=mid:1") + 1] == f"a=extmap:6 {PLAYOUT_DELAY_URI}"
  assert out.count(f"a=extmap:6 {PLAYOUT_DELAY_URI}") == 1
  assert out[-1] == ""
