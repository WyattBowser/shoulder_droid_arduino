#include <Adafruit_NeoPixel.h>
#include "CONFIG.h"


class LedController{
public:
  LedController();

  bool update();
  void setAnimation(const int anim [][4], int num);

  void setColor(int r, int g, int b);
  void off();

private:
  Adafruit_NeoPixel pixels;
  const int (*animation)[4];
  int num_frames_{0};
  unsigned long current_frame_delay_ms_{0};
  unsigned long last_frame_swap_ms_{0};
  int current_frame_index_{0};
  unsigned long current_time_ = millis();
};