#pragma once
#include "led_controller.h"
#include "async_servo.h"
#include "temp_push_button.h"
#include "eye_animations.h"
#include "CONFIG.h"

class ShoulderDroid {
public:
  ShoulderDroid();

  void setup();
  void process();

  bool shouldMoveNeck();
  bool shouldStartEyeAnimation();

private:
  LedController eye_;
  AsyncServo pitch_;
  AsyncServo yaw_;
  TempPushButton t_pose_btn_;
  
  unsigned long current_time_ms_;
  bool neck_was_moving_{false};
  unsigned long neck_delay_ms_{0};
  unsigned long last_neck_movement_{0};
  static constexpr long MAX_NECK_DELAY_MS = 7000;
  static constexpr long MIN_NECK_DELAY_MS = 1000;
  static constexpr long SLOWEST_NECK_POS_TIME_MS = 500;
  static constexpr long FASTEST_NECK_POS_TIME_MS = 200;
  static constexpr int STARTING_PITCH_POS = 105;
  static constexpr int MIN_PITCH_POS = 95;
  static constexpr int MAX_PITCH_POS = 115;
  static constexpr int STARTING_YAW_POS = 90;
  static constexpr int MIN_YAW_POS = 0;
  static constexpr int MAX_YAW_POS = 180;
  void setNewNeckPos();

  bool eye_was_animated_{false};
  unsigned long eye_delay_ms_{0};
  unsigned long last_eye_animation_{0};
  static constexpr long MAX_EYE_DELAY_MS_ = 10000;
  static constexpr long MIN_EYE_DELAY_MS_ = 3000;
  void setNewEyeAnimation();
  static constexpr int MIN_SOLID_COLOR_DURATION = 3000;
  static constexpr int MAX_SOLID_COLOR_DURATION = 10000;
  int last_animation_{-1};
  bool t_pose_state_{false};
};