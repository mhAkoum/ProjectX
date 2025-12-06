#pragma once
#include <Arduino.h>
#include <math.h>
#include "spider_model.h"
#include "utils/vectors.h"


class Kinematics {
  public:

    Kinematics() {}

    // Setup the length of the model for leg compute
    void setLength(const SpiderModel::Length<3> lengths_) {
      lengths = lengths_;
    }
    
    // Setup the orientation function to move final order to leg orientation
    void setOrientation(void (*leg_pos_)(float angle[3])) {
      leg_pos = leg_pos_;
    }

    // Method which compute polar coordinate from cartesian position.
    virtual void cartesianToPolar(const Vectorf& pos, float output[3]) const;

    // Provide a measured value and compare it to the real intended value. It compute the error and save it in internal array.
    void computeError(Vectorf measured, Vectorf real) {
      measured.z -= 27;
      real.z -= 27;// Height form the ground of the spider
      
      float measure_angles[3];
      cartesianToPolar(measured, measure_angles); //TODO -12 on Z don't know why
      // calculate real degree and errors
      float real_angles[3];
      cartesianToPolar(real, real_angles);//TODO -12 on Z don't know why

      // save errors
      for (int j = 0; j < 3; j++) {
        corrections[j] = real_angles[j] - measure_angles[j];
      }
    }

    // Apply the previously computed correction to the inputed servo orders
    void applyCorrection(float angles[3]) const {
      for (int i = 0; i < 3; i++) {
        angles[i] += corrections[i];
      }
    }

    // Apply the orientation angle correction to the inputed servo orders
    void orientAngles(float angles[3]) const {
      if (leg_pos) {
        (*leg_pos)(angles);
      }
    }

  protected:
    SpiderModel::Length<3> lengths;
    float corrections[3];
    void (*leg_pos)(float angle[3]); // Function to handle angle depending on leg
};
