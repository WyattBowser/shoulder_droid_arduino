#include "Arduino.h"
static constexpr int ANIMATION_COUNT = 4;
                                                // R    G    B    Duration
static constexpr int BLINK_ANIMATION_FRAME_COUNT = 9;
static constexpr int BLINK_ANIMATION[BLINK_ANIMATION_FRAME_COUNT][4]= 
                                                {{255, 255, 255, 500},
                                                 {  0,   0,   0, 100},
                                                 {255, 255, 255, 250},
                                                 {  0,   0,   0, 100},
                                                 {255, 255, 255, 700},
                                                 {  0,   0,   0, 100},
                                                 {255, 255, 255, 700},
                                                 {  0,   0,   0, 100},
                                                 {255, 255, 255, 700}};

static constexpr int PROCESSING_ANIMATION_FRAME_COUNT = 15;
static constexpr int PROCESSING_ANIMATION[PROCESSING_ANIMATION_FRAME_COUNT][4] = 
                                                      {{  0,   0, 255, 200},
                                                       {255,   0,   0,  20},
                                                       {  0,   0, 255,  75},
                                                       {255,   0,   0,  25},
                                                       {  0,   0, 255,  50},
                                                       {255,   0,   0,  25},
                                                       {  0,   0, 255, 100},
                                                       {255,   0,   0,  10},
                                                       {  0,   0, 255, 100},
                                                       {255,   0,   0,  10},
                                                       {  0,   0, 255, 300},
                                                       {255,   0,   0,  25},
                                                       {  0,   0, 255,  50},
                                                       {255,   0,   0,  25},
                                                       {  0,   0, 255, 100}};

//For this one, we can edit the duration dynamically when we feed it into the led controller
static int SOLID_RED[1][4] =  {{255,  0,   0, 1000}};
static int SOLID_BLUE[1][4] = {{  0,  0, 255, 1000}};