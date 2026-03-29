#include "led_controller.h"

LedController::LedController() : pixels(NUM_LED, LED_PIN, NEO_GRB + NEO_KHZ800) {
  pixels.begin();
}

//Return true of animation is playing
//Return false if animation is not playing/is done playing
bool LedController::update() {
  /*Serial.print("Current Frame: " );
  Serial.print(current_frame_index_);
  Serial.print(" out of ");
  Serial.println(num_frames_);*/

  if (current_frame_index_ == num_frames_) { 
    Serial.println("Finished with animation");
    return false; 
  }
  
  current_time_ = millis();

  if (current_time_ - last_frame_swap_ms_ > current_frame_delay_ms_) {
    //Serial.println("Playing Animation");
    last_frame_swap_ms_ = current_time_;

    setColor(animation[current_frame_index_][0], 
      animation[current_frame_index_][1],
      animation[current_frame_index_][2]);

    current_frame_delay_ms_ = animation[current_frame_index_][3];
    current_frame_index_++;
  }
  return true;
}

void LedController::setAnimation(const int anim [][4], int num) {
  current_frame_delay_ms_ = 0;
  current_frame_index_ = 0;
  this->animation = anim;
  this->num_frames_ = num;
}

void LedController::setColor(int r, int g, int b) {
  pixels.setBrightness(255);
  for(int i = 0; i < NUM_LED; i++) {
    pixels.setPixelColor(i, pixels.Color(r, g, b));
  }
  pixels.show();
}

void LedController::off() { 
  pixels.clear();
  pixels.show();
}