from openpilot.system.webrtc.device.messaging import device_power_w


def test_power_draw_when_the_device_measures_it():
  assert device_power_w(7.24, 5.5, 13948, 647) == 7.2


def test_a_comma_four_gets_its_supply_from_the_panda():
  # route c17ea97dc5472650/0000004d: powerDrawW 0.0, 13.95 V x 0.65 A from the panda
  assert device_power_w(0.0, 5.5, 13948, 647) == 9.0


def test_then_the_compute_module_alone_and_then_nothing():
  assert device_power_w(0.0, 5.54, None, None) == 5.5
  assert device_power_w(0.0, 5.54, 0, 0) == 5.5
  assert device_power_w(0.0, 0.0, None, None) is None
