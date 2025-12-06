#pragma once

#include <Servo.h>
//#include <RP2040_ISR_Servo.h>
#include <Arduino.h>

#define MOTORS_NUMBER 12

const int servo_emergency[MOTORS_NUMBER] = {
  90, 90, 160,
  90, 90, 20,
  90, 90, 20,
  90, 90, 160
};

const int servo_zero[MOTORS_NUMBER] = {
  90, 90, 90,
  90, 90, 90,
  90, 90, 90,
  90, 90, 90
};


/*const int servo_limit[MOTORS_NUMBER][2] = {
  {60, 165}, {10, 120}, {65, 165}, // R2 H[60 (rear) / 170 (front)] F[10 (up) / 130 (down)] T[50 (down) / 170 (up)]
  {10, 110}, {65, 160}, {15, 115}, // R1 H[10 (rear) / 120 (front)] F[50 (down) / 170 (up)] T[10 (up) / 140 (down)]
  {10, 110}, {65, 160}, {15, 115}, // L1 H[10 (front) / 120 (rear)] F[50 (down) / 170 (up)] T[10 (up) / 140 (down)]
  {60, 165}, {10, 120}, {65, 165}, // L2 H[60 (front) / 170 (rear)] F[10 (up) / 130 (down)] T[50 (down) / 170 (up)]
  
//  {60, 180}, {0, 120}, {40, 170}, //R2
//  {5, 120}, {60, 181}, {10, 160}, //R1
//  {5, 120}, {60, 181}, {10, 160}, //L1
//  {60, 180}, {0, 120}, {40, 170}, //L2
};
*/


//template<int N> class Motors{
class Motors{
    public:
        /*
         *  Create a N motors controller.
         *  motor will be called by index 0..N and associate with corresponding pin
         * Only need to work with generic 0..N pins no hardware pin
         */
        Motors() { }

        /*
         * Attach the provided pins to the corresponding servo instance
         */
        void attachServo(const int pins[MOTORS_NUMBER]) {
            for (int i = 0; i < MOTORS_NUMBER; i++) {
                servos[i].attach(pins[i]);
                #if (defined(ARDUINO_NANO_RP2040_CONNECT))                
                delay(20);
                #endif                
            }
        }

        void setLimits(const int limits[MOTORS_NUMBER][2]) {
            for (int i = 0; i < MOTORS_NUMBER; i++) {
              servo_limit[i][0] = limits[i][0];
              servo_limit[i][1] = limits[i][1];
            }
        }

        /*
         * Get the current estimated angle position of the servo motor
         */
        float getAngle(int index)  {
//        float getAngle(int index) const {
            return servos[index].read();
        }

        /*
         * Set the servo motor angle
         * index - number of the servo motor from 0 to N
         * angle - angle in degree to apply
         *
         * This function will check ranges and apply emergency position if outside
         */
        void setServo(int index, float angle) {

          // Check servo limit and cut if it outpasses
          if (angle < servo_limit[index][0]) {
            angle = servo_limit[index][0];
          } else if (servo_limit[index][1] < angle) {
            angle = servo_limit[index][1];
          }
                        
/*            if (angle < servo_limit[index][0] || servo_limit[index][1] < angle) {
              Serial.println("Servo set bad position");
              Serial.println(angle);
              Serial.println(index);

              emergency();

            }*/

            servos[index].write(angle);
            //Serial.println(angle);
        }

        /*
         * Emergency abort
         * Will place the spider in safety position and exit code
         */
        void emergency() {
          for (int j = 2; j >= 0; j--) {
            for (int i = 0; i < 4; i++) { //4 pattes
              servos[i*3 + j].write(servo_emergency[i*3 + j]);
            }
            delay(300);
          }
          exit(1);
        }

        void zeros() {
          for (int j = 2; j >= 0; j--) {
            for (int i = 0; i < 4; i++) { //4 pattes
              servos[i*3 + j].write(servo_zero[i*3 + j]);
            }
            delay(300);
          }
        }

    private:
        Servo servos[MOTORS_NUMBER];
        int servo_limit[MOTORS_NUMBER][2];


};
