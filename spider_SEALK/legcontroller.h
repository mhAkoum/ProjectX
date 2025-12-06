#pragma once

#include "utils/vectors.h"
#include "motors.h"
#include "leg.h"

#include "lib/ArduinoQueue/ArduinoQueue.h"

#define LEG_NUMBER 4

struct Order {
  enum:uint8_t{POS, WAIT} tag;
  uint8_t index; // Index of the leg
  float speed; // Speed in mm/s
  Vectorf target; // position target in cm
};

extern Motors motorsController;

class LegController {
  public:

    // Constructor with the previously initialised instance of motor controller
    LegController(Motors& motors_) : motors(motors_){}

    // Return reference to leg at index
    Leg& getLeg(int index) {
      return legs[index];
    }



    void building_pos() {
      legs[0].servos_zeros();
    }

    // Add an order to the queue to be processed
    void addPosition(Order ord) {
      q.enqueue(ord);
    }

    // Process all currently queued orders. Respecting the speed time defined
    void process_orders() {
      // Pop angles, speed for motors to execute
      while (pop_orders()) {
        unsigned long mtime = micros();
        #if (defined(ARDUINO_NANO_RP2040_CONNECT))
          interrupts();
        #else
          sei();
        #endif
        while (!execute_orders(micros() - mtime)) {
          mtime = micros();
          delayMicroseconds(500);
        }
      }

    }

  private:
    Motors motors;
    Leg legs[LEG_NUMBER];

    ArduinoQueue<Order> q{100};

    // Dequeue orders and apply it to the correct leg until a wait order or end of queue
    bool pop_orders() {
      if (q.isEmpty()) {
        return false;
      }
      
      while (!q.isEmpty()) {
        Order ord = q.dequeue();
        if (ord.tag == Order::WAIT) {
          break;
        }
        legs[ord.index].setTargetPos(ord.target);
        legs[ord.index].setMoveSpeed(ord.speed);
      }
      return true;
    }

    // Execute orders applyed for each leg
    bool execute_orders(double elapsed_time) {
      bool arrived = true;
      for (int i = 0; i < LEG_NUMBER; i++) {
        if (!legs[i].process(1000000./elapsed_time)) {
          arrived = false;
        }
      }
      return arrived;
    }
};
