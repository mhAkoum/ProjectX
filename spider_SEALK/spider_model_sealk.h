#pragma once
#include "spider_model.h"

class SpiderSEALK : public SpiderModel {
  public:
    SpiderSEALK() : SpiderModel(

      // Expected values (cartesian) for common leg tip positions
      -27,  // z offset value (also the default value for leg tip when sitting and waiting, body and all legs on the ground)
      75,   // x default value for leg tip (sitting and waiting) // 70
//      0,    //  y default value for leg tip (sitting and waiting)
      -40,  // z value for standing position (bod in the air, legs on the ground)
      -15,  // z value for raising a leg when walking (leg in the air)
      55,   // y value for leg tip when advancing of one step // 50

      // Values about body and leg sizes
      65,                     // body side length in mm (distance between the front hip servo arm and the rear hip servo arm of the same side, ie. left or right)
      {30.5f, 53.0f, 79.5f},  // legs lengths (hip length, femur lenght and tibia lenght in mm)

      // Speeds configuration
      #if (defined(ARDUINO_NANO_RP2040_CONNECT))
      // For RP2040_CONNECT boards
        333,  // speed for the leg movement when performing a rotation 
        555,  // speed for the leg movement when performing a step forward or backward
        333,  // speed for the body displacement
        167   // speed when standing or sitting 
//        333,  // speed for the leg movement when performing a rotation 
//        666,  // speed for the leg movement when performing a step forward or backward
//        333,  // speed for the body displacement
//        167   // speed when standing or sitting 
      #else
      // For Arduino Nano boards
        1000,   // speed for the leg movement when performing a rotation 
        2000,   // speed for the leg movement when performing a step forward or backward
        1000,   // speed for the body displacement
        500     // speed when standing or sitting                  
      #endif
  ){};
};
