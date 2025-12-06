#pragma once
#include "Arduino.h"

class SpiderModel {
  public:
    SpiderModel() = delete;

    template <int NNode> struct Length {

      template<typename... Args> Length(Args... args) : values{args...}{}

      Length(const float values_[NNode]) {
        for (int i = 0; i < NNode; i++) {
          values[i] = values_[i];
        }
      }

      int operator[](int index) const {
        return values[index];
      }

      private:
      float values[NNode];
    };

  protected:
  // 6 expected positions (cartesian) for leg tip, 4 values about body and leg sizes, 4 values about speed movements
  SpiderModel(const float zOffset, const float xDefault, const float zStand, const float zUp, const float yStep, 
              const float bodySideLength, const Length<3> legsLengths,
              const float rotationSpeed, const float legSpeed, const float bodySpeed, const float standSitSpeed) : 
              z_offset(zOffset), x_default(xDefault), z_default(zOffset), z_stand(zStand), z_up(zUp), y_step(yStep), 
              body_side_length(bodySideLength), legs_lengths{ legsLengths }, 
              rotation_speed(rotationSpeed), leg_speed(legSpeed), body_speed(bodySpeed), stand_sit_speed(standSitSpeed){}

  public:
    // Expected values (cartesian) for common leg tip positions
    const float z_offset;
    const float x_default;
    const float z_default;
    const float z_stand;
    const float z_up;
    const float y_step;

    // Values about body and leg sizes
    const float body_side_length;
    const Length<3> legs_lengths;

    // Speed configuration
    const float rotation_speed;
    const float leg_speed;
    const float body_speed;
    const float stand_sit_speed;
};
