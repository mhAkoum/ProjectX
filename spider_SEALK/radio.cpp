#include "body.h"
#include "radio.h"
#include "trajectory.h"

#if defined(RADIO)

void Radio::init() {
    radio.begin();
    radio.openReadingPipe(1,pipe);
    radio.setRetries(0, 15);
    radio.setPALevel(RF24_PA_HIGH);
    radio.startListening();
}

bool Radio::process(Trajectory& trajectory, Body& body) {
  int order;
  int ACK = 1;
  while(radio.available()){
    radio.read( &order, sizeof(int));
    radio.closeReadingPipe(pipe);
    radio.openWritingPipe(pipe);
    for(int i = 0; i < 100; i++){
      radio.write(&ACK,1);
//      if ((i%10) == 0)
//        Serial.println("YOo");
    }
 //   Serial.println("1");
    radio.openReadingPipe(1, pipe);
    radio.startListening();
    switch(order){
        case orders::BACKWARD:
          trajectory.step_backward(1);
          break;
        case orders::FORWARD:
          trajectory.step_forward(1);
          break;
        case orders::CRAB_RIGHT:
          trajectory.crab_step_right(1);
          break;
        case orders::CRAB_LEFT:
          trajectory.crab_step_left(1);
          break;
        case orders::TURN_LEFT:
          trajectory.turn_left(1);
          break;
        case orders::TURN_RIGHT:
          trajectory.turn_right(1);
          break;
        case orders::STAND:
          trajectory.stand();
          break;
        case orders::DONE:
          return false;          
          break;
      }
  }
  return true;
}
#endif
