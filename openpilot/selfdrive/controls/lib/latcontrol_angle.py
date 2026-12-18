import math

from openpilot.cereal import log
from openpilot.selfdrive.controls.lib.latcontrol import LatControl

# TODO This is speed dependent
STEER_ANGLE_SATURATION_THRESHOLD = 2.5  # Degrees
# Rivian: the EPS caps how fast the commanded angle may change (about 18 deg/s above 37 mph), so in a quick curve reversal
# the carcontroller holds the angle back and the wheel trails by a few degrees until it catches up. That isn't
# saturation unless the holding back lasts longer than this.
RATE_LIMIT_GRACE = 2.0  # seconds


class LatControlAngle(LatControl):
  def __init__(self, CP, CP_SP, CI, dt):
    super().__init__(CP, CP_SP, CI, dt)
    self.sat_check_min_speed = 5.
    self.use_steer_limited_by_safety = CP.brand in ("tesla", "hyundai")
    self.rate_limit_grace = CP.brand == "rivian"
    self.limited_time = 0.

  def update(self, active, CS, VM, params, steer_limited_by_safety, desired_curvature, calibrated_pose, curvature_limited, lat_delay):
    angle_log = log.ControlsState.LateralAngleState.new_message()

    if not active:
      angle_log.active = False
      angle_steers_des = float(CS.steeringAngleDeg)
    else:
      angle_log.active = True
      angle_steers_des = math.degrees(VM.get_steer_from_curvature(-desired_curvature, CS.vEgo, params.roll))
      angle_steers_des += params.angleOffsetDeg

    if self.use_steer_limited_by_safety:
      # these cars' carcontrollers calculate max lateral accel and jerk, so we can rely on carOutput for saturation
      angle_control_saturated = steer_limited_by_safety
    else:
      # for cars which use a method of limiting torque such as a torque signal (Nissan and Toyota)
      # or relying on EPS (Ford Q3), carOutput does not capture maxing out torque  # TODO: this can be improved
      angle_control_saturated = abs(angle_steers_des - CS.steeringAngleDeg) > STEER_ANGLE_SATURATION_THRESHOLD
    self.limited_time = self.limited_time + self.dt if (active and steer_limited_by_safety) else 0.
    limited = self.rate_limit_grace and steer_limited_by_safety and self.limited_time < RATE_LIMIT_GRACE
    angle_log.saturated = bool(self._check_saturation(angle_control_saturated, CS, limited, curvature_limited))
    angle_log.steeringAngleDeg = float(CS.steeringAngleDeg)
    angle_log.steeringAngleDesiredDeg = angle_steers_des
    return 0, float(angle_steers_des), angle_log

  def reset(self):
    super().reset()
    self.limited_time = 0.
