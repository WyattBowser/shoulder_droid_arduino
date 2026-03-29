#include "shoulder_droid.h"

ShoulderDroid::ShoulderDroid() {};

void ShoulderDroid::setup() {
  t_pose_btn_ = TempPushButton("T-Pose Button", 12, INPUT_PULLUP);
  pitch_.attach(PITCH_SERVO_PIN, STARTING_PITCH_POS);
  yaw_.attach(YAW_SERVO_PIN, STARTING_YAW_POS);
  randomSeed(analogRead(A0));
  //eye_.setColor(255,255,255);
  eye_.off();
}

void ShoulderDroid::process() {

  if (t_pose_btn_.isPushed()) { 
    t_pose_state_ = true;
    yaw_.moveTo(STARTING_YAW_POS, 1000);
    pitch_.moveTo(STARTING_PITCH_POS, 1000);
    eye_.setColor(255, 255, 255);
  }
  
  //Stay in tpose state until power cycle.
  //  This will help us for matanence. 
  if(t_pose_state_) {
    pitch_.update();
    yaw_.update();
    return;
  }

  current_time_ms_ = millis();
  bool neck_moving = pitch_.update() && yaw_.update();

  if (!neck_moving) {
    if (neck_was_moving_) {
      //Create new delay
      neck_was_moving_ = false;
      last_neck_movement_ = current_time_ms_;
      neck_delay_ms_ = random(MIN_NECK_DELAY_MS, MAX_NECK_DELAY_MS+1);
    }
    
    if (shouldMoveNeck()) {
      neck_was_moving_ = true;
      setNewNeckPos();
    }
  }


  bool eye_doing_animation = eye_.update();
  if (!eye_doing_animation) {
    if (eye_was_animated_) {
      eye_was_animated_ = false;
      last_eye_animation_ = current_time_ms_;
      eye_delay_ms_ = random(MIN_EYE_DELAY_MS_, MAX_EYE_DELAY_MS_+1);
    }

    if (shouldStartEyeAnimation()) {
      eye_was_animated_ = true;
      setNewEyeAnimation();
    }
  }
}

bool ShoulderDroid::shouldMoveNeck() {
  if (current_time_ms_ - last_neck_movement_ > neck_delay_ms_) { return true; }
  return false;
}

bool ShoulderDroid::shouldStartEyeAnimation() {
  if (current_time_ms_ - last_eye_animation_ > eye_delay_ms_) { 
    //Serial.println("We should play a new animation");
    return true;
  }
    //Serial.println("We should NOT play a new animation");
  return false;
}

void ShoulderDroid::setNewNeckPos() {
  pitch_.moveTo(
    random(MIN_PITCH_POS, MAX_PITCH_POS+1), 
    random(SLOWEST_NECK_POS_TIME_MS, FASTEST_NECK_POS_TIME_MS+1));
  yaw_.moveTo(
    random(MIN_YAW_POS, MAX_YAW_POS+1), 
    random(SLOWEST_NECK_POS_TIME_MS, FASTEST_NECK_POS_TIME_MS+1));
}

void ShoulderDroid::setNewEyeAnimation() {

  int animation_number{-1};
  while (animation_number == last_animation_) {
    animation_number = random(ANIMATION_COUNT+1);
  }
  //Serial.println("Setting new animation");

  switch (animation_number) {
    case 1:
      eye_.setAnimation(BLINK_ANIMATION, BLINK_ANIMATION_FRAME_COUNT);
      break;
    case 2:
      eye_.setAnimation(PROCESSING_ANIMATION, PROCESSING_ANIMATION_FRAME_COUNT);
      break;
    case 3:
      SOLID_RED[0][3] = random(MIN_SOLID_COLOR_DURATION, MAX_SOLID_COLOR_DURATION);
      eye_.setAnimation(SOLID_RED, 1);
      break;
    case 4:
      //SOLID_BLUE[0][3] = random(MIN_SOLID_COLOR_DURATION, MAX_SOLID_COLOR_DURATION);
      eye_.setAnimation(SOLID_BLUE, 1);
      break;
  }
}