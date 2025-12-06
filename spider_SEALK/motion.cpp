#include "motion.h"

#ifndef R1
#define R1 1 
#endif

#ifndef R2
#define R2 0 
#endif

#ifndef L1
#define L1 2 
#endif

#ifndef L2
#define L2 3 
#endif


Motion::Motion(LegController& legController_) : legController(legController_) {

}

//#define PHOTOS_WAITS 1

void Motion::initLegs()  {
    /*   Forward
     *   y
     *   ^
     *   |
     *   o---> x
     */

    float x_side = 2.f * model->x_default + model->body_side_length;
    float y_side = 2.f * model->y_step + model->body_side_length;
    float y_side_step =  model->y_step + model->body_side_length;
    float y_step = model->y_step;
    float side_diagonal = sqrt(x_side*x_side + y_step*y_step);

    float c = sqrt(x_side*x_side + y_side_step*y_side_step);
    float alpha = acos((side_diagonal*side_diagonal + y_side*y_side - c*c) / 2.f / side_diagonal / y_side);

    // Site for turn
    turn1.x = (side_diagonal - model->body_side_length) / 2.f;
    turn1.y = model->y_step / 2.f;
    turn0.x = turn1.x - y_side * cos(alpha);
    turn0.y = y_side * sin(alpha) - turn1.y - model->body_side_length;

    for (int i = 0; i < 4; i++) {
        legController.getLeg(i).setCurrentPos({model->x_default,  model->y_step,
                model->z_default});
    }
    legWait();
}

void Motion::legMove(int index, Vectorf pos, bool wait) {
    legController.addPosition({Order::POS, (uint8_t)index, current_speed, pos});
    if (wait) {
        legWait();
    }
}


void Motion::move_all_leg(int16_t x, int16_t y, int16_t z) {
    for (int i = 0; i < 4; i++) {
      legMove(i, {x, y, z});
    }
    legWait();  
}

void Motion::legWait() {
    legController.addPosition({Order::WAIT});
    legController.process_orders(); // process current orders because need to wait
}

/*********************************/
/*         BASIC MOVES           */
/*********************************/

/*** Starting position (sitting at boot) ***/
void Motion::default_pos() {
  // Set the default values with z at the ground
  move_all_leg(model->x_default, model->y_step, model->z_default);

  // Equivalent to legWait for boot
  
//  for (int i = 0; i < 4; i++) {
 //   legMove(i, {model->x_default, model->y_step, model->z_default}, true);
 // } 
}
/**************************************************/

/*** Standing position ***/
void Motion::stand(uint16_t duration) {
  current_speed = model->stand_sit_speed; // Set the movement speed

  // Lower z position to elevate the body
  move_all_leg(KEEP, KEEP, model->z_stand);

  delay(duration);
}
/**************************************************/

/*** Sitting position ***/
void Motion::sit(uint16_t duration) {
  current_speed = model->stand_sit_speed; // Set the movement speed

  // Raise the position in z to the ground to lower the body
  move_all_leg(KEEP, KEEP, model->z_default);

  delay(duration);
}
/**************************************************/

/*** Step forward ***/
void Motion::step_forward() {
//  direction = direction::FORWARD; // Set the direction

#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  // Move 1 to 2: raise, advance and rest the front right leg
  current_speed = model->leg_speed;  // Set the movement speed
  legMove(R2, {model->x_default, 2.f * model->y_step, model->z_up}, true);
  legMove(R2, {KEEP, KEEP, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif


  // Move 3: move the body
  current_speed = model->body_speed; // Set the movement speed
  legMove(R2, {model->x_default, model->y_step, model->z_stand});
  legMove(R1, {model->x_default, 2.f * model->y_step, model->z_stand});
  legMove(L1, {model->x_default, 0.f, model->z_stand});
  legMove(L2, {model->x_default, 2.f * model->y_step, model->z_stand}, true);
  // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions

//#ifdef PHOTOS_WAITS
//  delay(2000);
//#endif

  // Move 4 to 9: bring the other 3 legs one by one
  current_speed = model->leg_speed; // Set the movement speed  

  
  // Move 4 to 5: bring back rear right leg 
  legMove(R1, {model->x_default, model->y_step, model->z_up}, true);
  legMove(R1, {KEEP, KEEP, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

//#ifdef PHOTOS_WAITS
//  delay(2000);
//#endif

  // Move 6 to 7: bring back rear left leg 
  legMove(L2, {model->x_default, model->y_step, model->z_up}, true);
  legMove(L2, {KEEP, KEEP, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

//#ifdef PHOTOS_WAITS
//  delay(2000);
//#endif


  // Move 8 to 9: bring back front left leg 
  legMove(L1, {model->x_default, model->y_step, model->z_up}, true);
  legMove(L1, {KEEP, KEEP, model->z_stand}, true);
  // Wait after each move for the servo to reach its position   


//#ifdef PHOTOS_WAITS
//  delay(5000);
//#endif
  
}
/**************************************************/

/*** Step back ***/
void Motion::step_backward() {


#ifdef PHOTOS_WAITS
  delay(5000);
#endif
  
  // Move 1 to 2: raise, step back and rest the back left leg
  current_speed = model->leg_speed; // Set the movement speed
  legMove(L2, {model->x_default, 2.f * model->y_step, model->z_up}, true);
  legMove(L2, {KEEP, KEEP, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 3: move the body
  current_speed = model->body_speed; // Set the movement speed
  legMove(R2, {model->x_default, 2.f * model->y_step, model->z_stand});
  legMove(R1, {model->x_default, 0.f, model->z_stand});
  legMove(L1, {model->x_default, 2.f * model->y_step, model->z_stand});
  legMove(L2, {model->x_default, model->y_step, model->z_stand}, true);
  // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 4 to 9: bring back the other 3 legs one by one
  current_speed = model->leg_speed;


  // Move 4 to 5: bring back front left leg 
  legMove(L1, {model->x_default, model->y_step, model->z_up}, true);
  legMove(L1, {KEEP, KEEP, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 6 to 7: bring back front right leg 
  legMove(R2, {model->x_default, model->y_step, model->z_up}, true);
  legMove(R2, {KEEP, KEEP, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 8 to 9: bring back rear right leg 
  legMove(R1, {model->x_default, model->y_step, model->z_up}, true);
  legMove(R1, {KEEP, KEEP, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  
}
/**************************************************/

/*** Turn left ***/
void Motion::turn_left(bool lastmovement) {
  current_speed = model->rotation_speed; // Set the movement speed

#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  // Move 1 to 2: raise, turn left and rest the front left leg
  legMove(L1, {turn1.x, turn1.y, model->z_up}, true);
  legMove(L1, {turn1.x, turn1.y, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif


  // Move 3 to 4: raise, turn left and rest the rear left leg
  legMove(L2, {turn0.x, turn0.y, model->z_up}, true);
  legMove(L2, {turn0.x, turn0.y, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif


  // Move 5 to 6: raise, turn left and rest the rear right leg
  legMove(R1, {turn1.x, turn1.y, model->z_up}, true);
  legMove(R1, {turn1.x, turn1.y, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 7 to 8: raise, turn left and rest the front right leg
  legMove(R2, {turn0.x, turn0.y, model->z_up}, true);
  legMove(R2, {turn0.x, turn0.y, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif


  // Move 9: move the body
  legMove(R2, {turn1.x, turn1.y, model->z_stand});
  legMove(R1, {turn0.x, turn0.y, model->z_stand});
  legMove(L1, {turn0.x, turn0.y, model->z_stand});
  legMove(L2, {turn1.x, turn1.y, model->z_stand}, true); 
  // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions


  // If it was the last step for the rotation, reset leg to blue point for next movement: move 10 to 17
  if (lastmovement) {
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 10 to 11: raise, turn left and rest the front left leg back to default position
    legMove(L1, {model->x_default, model->y_step, model->z_up}, true);
    legMove(L1, {KEEP, KEEP, model->z_stand}, true);
    // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

    // Move 12 to 13: raise, turn left and rest the rear left leg back to default position
    legMove(L2, {model->x_default, model->y_step, model->z_up}, true);
    legMove(L2, {KEEP, KEEP, model->z_stand}, true);
    // Wait after each move for the servo to reach its position

 #ifdef PHOTOS_WAITS
  delay(2000);
#endif
   
    // Move 14 to 15: raise, turn left and rest the rear right leg back to default position
    legMove(R1, {model->x_default, model->y_step, model->z_up}, true);
    legMove(R1, {KEEP, KEEP, model->z_stand}, true);
    // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
   
    // Move 16 to 17: raise, turn left and rest the front right leg back to default position
    legMove(R2, {model->x_default, model->y_step, model->z_up}, true);
    legMove(R2, {KEEP, KEEP, model->z_stand}, true);
    // Wait after each move for the servo to reach its position
  }

#ifdef PHOTOS_WAITS
  delay(5000);
#endif


}
/**************************************************/

/*** Turn right ***/
void Motion::turn_right(bool lastmovement) {
  current_speed = model->rotation_speed;// Set the movement speed

#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  // Move 1 to 2: raise, turn right and rest the front right leg
  legMove(R2, {turn1.x, turn1.y, model->z_up}, true);
  legMove(R2, {turn1.x, turn1.y, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif


  // Move 3 to 4: raise, turn right and rest the rear right leg
  legMove(R1, {turn0.x, turn0.y, model->z_up}, true);
  legMove(R1, {turn0.x, turn0.y, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 5 to 6: raise, turn right and rest the rear left leg
  legMove(L2, {turn1.x, turn1.y, model->z_up}, true);
  legMove(L2, {turn1.x, turn1.y, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 7 to 8: raise, turn right and rest the front left leg
  legMove(L1, {turn0.x, turn0.y, model->z_up}, true);
  legMove(L1, {turn0.x, turn0.y, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 9: move the body
  legMove(R2, {turn0.x, turn0.y, model->z_stand});
  legMove(R1, {turn1.x, turn1.y, model->z_stand});
  legMove(L1, {turn1.x, turn1.y, model->z_stand});
  legMove(L2, {turn0.x, turn0.y, model->z_stand}, true); 
  // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions
  
#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // If it was the last step for the rotation, reset leg to blue point for next movement: move 10 to 17
  if (lastmovement) {
    // Move 10 to 11: raise, turn right and rest the front right leg back to default position
    legMove(R2, {model->x_default, model->y_step, model->z_up}, true);
    legMove(R2, {model->x_default, model->y_step, model->z_stand}, true);
    // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

    // Move 12 to 13: raise, turn right and rest the rear right leg back to default position
    legMove(R1, {model->x_default, model->y_step, model->z_up}, true);
    legMove(R1, {model->x_default, model->y_step, model->z_stand}, true);
    // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

    // Move 14 to 15: raise, turn right and rest the rear left leg back to default position
    legMove(L2, {model->x_default, model->y_step, model->z_up}, true);
    legMove(L2, {model->x_default, model->y_step, model->z_stand}, true);
    // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

    // Move 16 to 17: raise, turn right and rest the front left leg back to default position
    legMove(L1, {model->x_default, model->y_step, model->z_up}, true);
    legMove(L1, {model->x_default, model->y_step, model->z_stand}, true);
    // Wait after each move for the servo to reach its position
  }

#ifdef PHOTOS_WAITS
  delay(5000);
#endif

}
/**************************************************/

/*********************************/
/*         ADVANCED MOVES        */
/*********************************/

// COMMENTED OUT TO SAVE MEMORY - Only basic movements needed for tag tracking
/*
/*** Step left ***/
void Motion::crab_step_left() {




#ifdef PHOTOS_WAITS
  delay(5000);
#endif
  
  // Move 1 to 2: raise, move to right and rest the front left leg
  current_speed = model->leg_speed; // Set the movement speed
  legMove(L1, {model->x_default + model->y_step, model->y_step, model->z_up}, true);
  legMove(L1, {KEEP, KEEP, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 3: move the body
  current_speed = model->body_speed; // Set the movement speed 
  legMove(L1, {model->x_default, model->y_step, model->z_stand});
  legMove(L2, {model->x_default - model->y_step,  model->y_step, model->z_stand});
  legMove(R1, {model->x_default + model->y_step, model->y_step, model->z_stand});
  legMove(R2, {model->x_default + model->y_step,  model->y_step, model->z_stand}, true);
  // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 4 to 9: bring the other 3 legs one by one
  current_speed = model->leg_speed; // Set the movement speed 

  // Move 4 to 5: bring back rear left leg 
  legMove(L2, {model->x_default, model->y_step, model->z_up}, true);
  legMove(L2, {KEEP, KEEP, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 6 to 7: bring back rear right leg 
  legMove(R1, {model->x_default, model->y_step, model->z_up}, true);
  legMove(R1, {KEEP, KEEP, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 8 to 9: bring back front right leg 
  legMove(R2, {model->x_default, model->y_step, model->z_up}, true);
  legMove(R2, {KEEP, KEEP, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(5000);
#endif



}
/**************************************************/

/*** Step right ***/
void Motion::crab_step_right()  {


  
  // Move 1 to 2: raise, move to right and rest the front left leg
  current_speed = model->leg_speed; // Set the movement speed

#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  legMove(R2, {model->x_default + model->y_step, model->y_step, model->z_up}, true);
  legMove(R2, {KEEP, KEEP, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 3: move the body
  current_speed = model->body_speed; // Set the movement speed 
  legMove(R2, {model->x_default, model->y_step, model->z_stand});
  legMove(R1, {model->x_default - model->y_step, model->y_step, model->z_stand});
  legMove(L1, {model->x_default + model->y_step, model->y_step, model->z_stand});
  legMove(L2, {model->x_default + model->y_step, model->y_step, model->z_stand}, true);
  // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 4 to 9: bring the other 3 legs one by one
  current_speed = model->leg_speed; // Set the movement speed 


  // Move 4 to 5: bring back rear left leg 
  legMove(R1, {model->x_default, model->y_step, model->z_up}, true);
  legMove(R1, {KEEP, KEEP, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 6 to 7: bring back rear right leg 
  legMove(L2, {model->x_default, model->y_step, model->z_up}, true);
  legMove(L2, {KEEP, KEEP, model->z_stand}, true);
  // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 8 to 9: bring back front right leg 
  legMove(L1, {model->x_default, model->y_step, model->z_up}, true);
  legMove(L1, {KEEP, KEEP, model->z_stand}, true);
  // Wait after each move for the servo to reach its position   

#ifdef PHOTOS_WAITS
  delay(5000);
#endif

}
/**************************************************/

// COMMENTED OUT TO SAVE MEMORY - Only basic movements needed for tag tracking
#if 0
/*** Rave ***/
void Motion::rave(bool firstmovement, bool lastmovement, uint16_t first_duration, uint16_t second_duration) {
  current_speed = model->body_speed; // Set the movement speed


#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  // Move 1 to 7: Bring all the legs to both sides (perpendicular)
  if (firstmovement) {
    // Move 1 to 2: raise, bring to the side and put down the front right leg 
    legMove(R2, {KEEP, 10, model->z_up}, true);
    legMove(R2, {KEEP, KEEP, model->z_stand}, true);
    // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

    // Move 3 to 4: raise, bring to the side and put down the rear left leg 
    legMove(L2, {KEEP, 10, model->z_up}, true);
    legMove(L2, {KEEP, KEEP, model->z_stand}, true);
    // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

    // Move 5 to 6: raise, bring to the side and put down the rear right leg
    legMove(R1, {KEEP, 10, model->z_up}, true);
    legMove(R1, {KEEP, KEEP, model->z_stand}, true);
    // Wait after each move for the servo to reach its position

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

    // Move 7: slide to the side the front left leg (no up and down to stay in balance)
    legMove(L1, {KEEP, 10, model->z_stand}, true);
    // Wait after move for the servo to reach its position
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  }
  
  // Move 8 to 9: Wave to left
  // Move 8: Lower both right legs to bring the right size of the body up
  legMove(R2, {KEEP, KEEP, -80});
  legMove(R1, {KEEP, KEEP, -80}, true);
  // Perform both orders at the same time and wait after the last move for the servos to reach their positions    

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  
  // Move 9: Raise both left legs to bring the left size of the body down
  legMove(L1, {KEEP, KEEP, model->z_default});
  legMove(L2, {KEEP, KEEP, model->z_default}, true);
  // Perform both orders at the same time and wait after the last move for the servos to reach their positions

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  delay(first_duration);

  // Move 10 to 11: Wave to right
  // Move 10: Lower both left legs to bring the left size of the body up
  legMove(L1, {KEEP, KEEP, -80});
  legMove(L2, {KEEP, KEEP, -80}, true);
  // Perform both orders at the same time and wait after the last move for the servos to reach their positions    

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 11: Raise both right legs to bring the right size of the body down
  legMove(R2, {KEEP, KEEP, model->z_default});
  legMove(R1, {KEEP, KEEP, model->z_default}, true);
  // Perform both orders at the same time and wait after the last move for the servos to reach their positions    

  delay(second_duration);

  
  // Move 12 to 20: return to default position
  if (lastmovement) {
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 12:  Set the body back to horizontal
    legMove(R2, {KEEP, KEEP, model->z_stand});
    legMove(R1, {KEEP, KEEP, model->z_stand});
    legMove(L1, {KEEP, KEEP, model->z_stand});
    legMove(L2, {KEEP, KEEP, model->z_stand}, true);
    // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 13 to 14: raise, turn left and rest the front right leg back to default position
    legMove(R2, {model->x_default, model->y_step, model->z_up}, true);
    legMove(R2, {KEEP, KEEP, model->z_stand}, true);
    // Wait after each move for the servo to reach its position
    
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 15 to 16: raise, turn right and rest the rear right leg back to default position
    legMove(R1, {model->x_default, model->y_step, model->z_up}, true);
    legMove(R1, {KEEP, KEEP, model->z_stand}, true);
    // Wait after each move for the servo to reach its position
    
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 17 to 18: raise, turn right and rest the front left leg back to default position
    legMove(L1, {model->x_default, model->y_step, model->z_up}, true);
    legMove(L1, {KEEP, KEEP, model->z_stand}, true);
//    legMove(L1, {model->x_default, model->y_step, model->z_stand}, true);
    // Wait after each move for the servo to reach its position
    
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 19 to 20: raise, turn left and rest the rear left leg back to default position
    legMove(L2, {model->x_default, model->y_step, model->z_up}, true);
    legMove(L2, {KEEP, KEEP, model->z_stand}, true);
//    legMove(L2, {model->x_default, model->y_step, model->z_stand}, true);
    // Wait after each move for the servo to reach its position
  }

#ifdef PHOTOS_WAITS
  delay(5000);
#endif


}
/**************************************************/

/*** Flex ***/
void Motion::flex(uint16_t first_duration, uint16_t second_duration) {

  current_speed = model->stand_sit_speed; // Set the movement speed

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 1: sit down
  sit(first_duration);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 2: stand up
  stand(second_duration);

#ifdef PHOTOS_WAITS
  delay(5000);
#endif

}
/**************************************************/

/*** Say hello ***/
void Motion::say_hello(bool firstmovement, bool lastmovement, uint16_t first_duration, uint16_t second_duration, uint8_t leg_id) {

  current_speed = model->rotation_speed; // Set the movement speed
  // Move 1 to 2: Put front right leg in position up 

  if (firstmovement) {
#ifdef PHOTOS_WAITS
  delay(5000);
#endif
    legMove(leg_id, {KEEP, KEEP, model->z_up}, true);
    legMove(leg_id, {20, 80, 60}, true); // 15, 80, 60
    // Wait after each move for the servo to reach its position
  }
  
  // Move 3 to 4: Wiggle the tip of the leg
  legMove(leg_id, {KEEP, KEEP, 80}, true);
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  delay(first_duration);

  legMove(leg_id, {KEEP, KEEP, 60}, true);
  // Wait after each move for the servo to reach its position

    delay(second_duration);

  // Move 5 to 6: Put down the front right leg
  if (lastmovement) {
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    legMove(leg_id, {model->x_default, model->y_step, model->z_up}, true);
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    legMove(leg_id, {KEEP, KEEP, model->z_stand}, true);
//    legMove(leg_id, {model->x_default, model->y_step, model->z_stand}, true);
    // Wait after each move for the servo to reach its position
  #ifdef PHOTOS_WAITS
  delay(3000);
#endif
  }


#ifdef PHOTOS_WAITS
  delay(2000);
#endif


}
/**************************************************/

/*** Applaud symetric ***/
void Motion::applaud_sym(uint16_t first_duration, uint16_t second_duration) {
  current_speed = model->leg_speed;  // Set the movement speed
#ifdef PHOTOS_WAITS
  delay(5000);
#endif

  // Move 1: raise both opposite legs (front right and rear left)
  legMove(R2, {KEEP, KEEP, model->z_up});
  legMove(L2, {KEEP, KEEP, model->z_up}, true);
  // Perform both orders at the same time and wait after the last move for the servos to reach their positions

  delay(first_duration);
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  // Move 2: put down front right leg and rear left leg
  legMove(R2, {KEEP, KEEP, model->z_stand});
  legMove(L2, {KEEP, KEEP, model->z_stand}, true);
  // Perform both orders at the same time and wait after the last move for the servos to reach their positions

    delay(second_duration);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  // Move 3: raise both opposite legs (front left and rear right)
  legMove(R1, {KEEP, KEEP, model->z_up});
  legMove(L1, {KEEP, KEEP, model->z_up}, true);
  // Perform both orders at the same time and wait after the last move for the servos to reach their positions

  delay(first_duration);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  // Move 4: put down front left leg and rear right leg
  legMove(R1, {KEEP, KEEP, model->z_stand});
  legMove(L1, {KEEP, KEEP, model->z_stand},true);
  // Perform both orders at the same time and wait after the last move for the servos to reach their positions
#ifdef PHOTOS_WAITS
  delay(5000);
#endif
    delay(second_duration);

} 
/**************************************************/

/*** Applaud wave ***/
void Motion::applaud_wave(uint16_t first_duration, uint16_t second_duration)  {
  current_speed = model->leg_speed; // Set the movement speed
#ifdef PHOTOS_WAITS
  delay(5000);
#endif
  // Move 1 to 2: Raise then put down the front right leg
  legMove(R2, {KEEP, KEEP, model->z_up}, true);
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  delay(first_duration);

  legMove(R2, {KEEP, KEEP, model->z_stand},true);
  // Wait after each move for the servo to reach its position
    delay(second_duration);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  // Move 3 to 4: Raise then put down the rear right leg
  legMove(R1, {KEEP, KEEP, model->z_up}, true);
 #ifdef PHOTOS_WAITS
  delay(2000);
#endif
  delay(first_duration);

 legMove(R1, {KEEP, KEEP, model->z_stand},true);
  // Wait after each move for the servo to reach its position
    delay(second_duration);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  // Move 5 to 6: Raise then put down the rear left leg
  legMove(L2, {KEEP, KEEP, model->z_up}, true);
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  delay(first_duration);

  legMove(L2, {KEEP, KEEP, model->z_stand},true);
  // Wait after each move for the servo to reach its position

    delay(second_duration);
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  // Move 7 to 8: Raise then put down the front left leg
  legMove(L1, {KEEP, KEEP, model->z_up}, true);
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
  delay(first_duration);

  legMove(L1, {KEEP, KEEP, model->z_stand},true);
  // Wait after each move for the servo to reach its position
    delay(second_duration);

#ifdef PHOTOS_WAITS
  delay(5000);
#endif
}
/**************************************************/

/*** Tap leg ***/
void Motion::tap_leg(uint16_t first_duration, uint16_t second_duration, uint8_t leg_id) {
  current_speed = model->rotation_speed; // Set the movement speed
#ifdef PHOTOS_WAITS
  delay(5000);
#endif
  // Move 1 to 2: Raise then put down the front right leg
  legMove(leg_id, {KEEP, KEEP, model->z_up}, true); 
      delay(first_duration);

 #ifdef PHOTOS_WAITS
  delay(2000);
#endif
 legMove(leg_id, {KEEP, KEEP, model->z_stand}, true);
  // Wait after each move for the servo to reach its position
    delay(second_duration);

#ifdef PHOTOS_WAITS
  delay(5000);
#endif
}
/**************************************************/

/*** Sputnik ***/
void Motion::sputnik(uint16_t duration) {

  uint8_t xy_pos = 90;//10;
  uint8_t z_pos_up = 80; //110
  uint8_t z_pos_intermediary = 40;
  
  
#ifdef PHOTOS_WAITS
  delay(5000);
#endif

//  if (firstmovement) {
    // Move 1: sit down
    sit();

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

    // Move 2: Put all legs up
    current_speed = model->leg_speed; // Set the movement speed
    legMove(R2, {xy_pos, xy_pos, z_pos_up}); 
    legMove(R1, {xy_pos, xy_pos, z_pos_up});
    legMove(L1, {xy_pos, xy_pos, z_pos_up});
    legMove(L2, {xy_pos, xy_pos, z_pos_up}, true);
    // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions
  //}

  // Move 3: wait without moving during the given time
  delay(duration);

  // Move 4-5: Get back to default position
 // if (lastmovement) {

    // Move 4: bring back all legs
//    legMove(R2, {model->x_default, model->y_step, z_pos_intermediary}); 
//    legMove(R1, {model->x_default, model->y_step, z_pos_intermediary});
//    legMove(L1, {model->x_default, model->y_step, z_pos_intermediary});
//    legMove(L2, {model->x_default, model->y_step, z_pos_intermediary}, true);
    // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions


    legMove(R2, {model->x_default, model->y_step, model->z_default}); 
    legMove(R1, {model->x_default, model->y_step, model->z_default});
    legMove(L1, {model->x_default, model->y_step, model->z_default});
    legMove(L2, {model->x_default, model->y_step, model->z_default}, true);
    // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

    // Move 6: stand up
    stand();

 // }
#ifdef PHOTOS_WAITS
  delay(5000);
#endif
}
/**************************************************/

/*** Scratch ***/
void Motion::scratch(uint16_t duration) {
    current_speed = model->stand_sit_speed; // Set the movement speed

  uint8_t x_intermediary_pos = 110;
  uint8_t y_intermediary_pos = 70;
  uint8_t z_intermediary_pos = 70;

  uint8_t x_pos = 135;
  uint8_t y_pos = 80;
  uint8_t z_pos = 10;


#ifdef PHOTOS_WAITS
  delay(5000);
#endif
//  if (firstmovement) {
    // Move 1: sit down
    sit();
    
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 2 to 3: bring the legs flat
    current_speed = model->leg_speed; // Set the movement speed

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 2: rise the tip of the legs
    legMove(R2, {x_intermediary_pos, y_intermediary_pos, z_intermediary_pos});
    legMove(R1, {x_intermediary_pos, y_intermediary_pos, z_intermediary_pos});
    legMove(L1, {x_intermediary_pos, y_intermediary_pos, z_intermediary_pos});
    legMove(L2, {x_intermediary_pos, y_intermediary_pos, z_intermediary_pos}, true);
    // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions
    
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 3: flatten all legs 
    legMove(R2, {x_pos, y_pos, z_pos});
    legMove(R1, {x_pos, y_pos, z_pos});
    legMove(L1, {x_pos, y_pos, z_pos});
    legMove(L2, {x_pos, y_pos, z_pos}, true);
    // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions
  //}
  
  // Move 4: wait without moving
  delay(duration);

  // Move 5-7: Get back to default position
//  if (lastmovement) {
    // Move 5: get back the legs to default (x, y) position with the tip up
    legMove(R2, {x_intermediary_pos, y_intermediary_pos, z_intermediary_pos});
    legMove(R1, {x_intermediary_pos, y_intermediary_pos, z_intermediary_pos});
    legMove(L1, {x_intermediary_pos, y_intermediary_pos, z_intermediary_pos});
    legMove(L2, {x_intermediary_pos, y_intermediary_pos, z_intermediary_pos}, true);
    // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions

    legMove(R2, {model->x_default, model->y_step, model->z_up});
    legMove(R1, {model->x_default, model->y_step, model->z_up});
    legMove(L1, {model->x_default, model->y_step, model->z_up});
    legMove(L2, {model->x_default, model->y_step, model->z_up}, true);


#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 6: sit down (tips of the legs to the ground)
//    sit();    
//#ifdef PHOTOS_WAITS
//  delay(2000);
//#endif
    
    // Move 7: stand up
    stand();
 // }
#ifdef PHOTOS_WAITS
  delay(5000);
#endif

}
/**************************************************/

/*** PLS ***/
void Motion::pls(uint16_t duration) {

  uint8_t x_intermediary_pos = 110;
  uint8_t y_intermediary_pos = 70;
  uint8_t z_intermediary_pos = 70;

  uint8_t x_pos = 160;
  uint8_t y_pos = 10;
  uint8_t z_pos = 10;


  
#ifdef PHOTOS_WAITS
  delay(5000);
#endif
//  if (firstmovement) {
    // Move 1: sit down
    sit();

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 2 to 3: bring the legs flat
    current_speed = model->leg_speed; // Set the movement speed

    // Move 2: rise the tip of the legs
    legMove(R2, {x_intermediary_pos, y_intermediary_pos, z_intermediary_pos});
    legMove(R1, {x_intermediary_pos, y_intermediary_pos, z_intermediary_pos});
    legMove(L1, {x_intermediary_pos, y_intermediary_pos, z_intermediary_pos});
    legMove(L2, {x_intermediary_pos, y_intermediary_pos, z_intermediary_pos}, true);
    // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions
#ifdef PHOTOS_WAITS
  delay(2000);
#endif

    // Move 3: bring the legs horizontally and flatten them all 
    legMove(R2, {x_pos, y_pos, z_pos});
    legMove(R1, {x_pos, y_pos, z_pos});
    legMove(L1, {x_pos, y_pos, z_pos});
    legMove(L2, {x_pos, y_pos, z_pos}, true);
    // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions
  //}

  // Move 4: wait without moving
  delay(duration);

  // Move 5-7: Get back to default position
//  if (lastmovement) {
    // Move 5: get back the legs to default (x, y) position with the tip up
    legMove(R2, {x_intermediary_pos, y_intermediary_pos, z_intermediary_pos});
    legMove(R1, {x_intermediary_pos, y_intermediary_pos, z_intermediary_pos});
    legMove(L1, {x_intermediary_pos, y_intermediary_pos, z_intermediary_pos});
    legMove(L2, {x_intermediary_pos, y_intermediary_pos, z_intermediary_pos}, true);
    // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions



    legMove(R2, {model->x_default, model->y_step, model->z_up});
    legMove(R1, {model->x_default, model->y_step, model->z_up});
    legMove(L1, {model->x_default, model->y_step, model->z_up});
    legMove(L2, {model->x_default, model->y_step, model->z_up}, true);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 6: sit down (tips of the legs to the ground)
 //   sit();
    
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 7: stand up
    stand();
  //}
#ifdef PHOTOS_WAITS
  delay(5000);
#endif
  
}
/**************************************************/


/*** Bolting ***/
void Motion::bolting(uint16_t duration, uint8_t leg_id) {

  uint8_t x_pos = 30;
  uint8_t y_pos = 150;
  uint8_t z_pos = 35;
  
#ifdef PHOTOS_WAITS
  delay(5000);
#endif
  // Move 1 to 2: spread the front right leg and the rear left leg
//  if (firstmovement) {
    current_speed = model->leg_speed; // Set the movement speed
    // Move 1: both leg up
    if (leg_id == 0 || leg_id == 2) {
      legMove(R2, {KEEP, KEEP, model->z_up});
      legMove(L2, {KEEP, KEEP, model->z_up}, true);
      // Perform both orders at the same time and wait after the last move for the servos to reach their positions
    } else {
      legMove(R1, {KEEP, KEEP, model->z_up});
      legMove(L1, {KEEP, KEEP, model->z_up}, true);
      // Perform both orders at the same time and wait after the last move for the servos to reach their positions
    }

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 2: spread both legs
    if (leg_id == 0 || leg_id == 2) {
      legMove(R2, {x_pos, y_pos, z_pos}); // 0, 3.f * model->y_step, 35
      legMove(L2, {x_pos, y_pos, z_pos}, true); //0, 3.f * model->y_step, 35
      // Perform both orders at the same time and wait after the last move for the servos to reach their positions
    } else {
      legMove(R1, {x_pos, y_pos, z_pos}); // 0, 3.f * model->y_step, 35
      legMove(L1, {x_pos, y_pos, z_pos}, true); //0, 3.f * model->y_step, 35
      // Perform both orders at the same time and wait after the last move for the servos to reach their positions
    }

  // Move 3: wait without moving
  delay(duration);

  // Move 4-5: Get back to default position
//  if (lastmovement) {
    // Move 4: bring back both legs
    if (leg_id == 0 || leg_id == 2) {
      legMove(R2, {model->x_default, model->y_step, model->z_up});
      legMove(L2, {model->x_default, model->y_step, model->z_up}, true);
      // Perform both orders at the same time and wait after the last move for the servos to reach their positions
    } else {
      legMove(R1, {model->x_default, model->y_step, model->z_up});
      legMove(L1, {model->x_default, model->y_step, model->z_up}, true);
      // Perform both orders at the same time and wait after the last move for the servos to reach their positions
    }
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 5: put down both legs
    if (leg_id == 0 || leg_id == 2) {
      legMove(R2, {KEEP, KEEP, model->z_stand});
      legMove(L2, {KEEP, KEEP, model->z_stand}, true);
      // Perform both orders at the same time and wait after the last move for the servos to reach their positions
    } else {
      legMove(R1, {KEEP, KEEP, model->z_stand});
      legMove(L1, {KEEP, KEEP, model->z_stand}, true);
      // Perform both orders at the same time and wait after the last move for the servos to reach their positions
    }

#ifdef PHOTOS_WAITS
  delay(5000);
#endif
  
}
/**************************************************/

/*** Wings ***/
void Motion::wings(bool firstmovement, bool lastmovement, uint16_t first_duration, uint16_t second_duration) {

uint8_t z_wings_up = 70;
uint8_t z_wings_down = 0;
uint8_t z_intermediary = 35;


#ifdef PHOTOS_WAITS
  delay(5000);
#endif
  // Move 1 to 3: rise all legs perpendicular to the body 
  if (firstmovement) {
    // Move 1: sit down
    sit(0);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 2 to 3: rise all legs perpendicular to the body 
    current_speed = model->leg_speed;  // Set the movement speed

    // Move 2: rise the tip of all legs
    move_all_leg(KEEP, KEEP, z_intermediary);
    // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

    // Move 3: move all legs to horizontal position, and lower tips
    move_all_leg(140, 0, z_wings_down);
    // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions
  }

#ifdef PHOTOS_WAITS
  delay(2000);
#endif


  // Move 4: rise all tips
  move_all_leg(KEEP, KEEP, z_wings_up);
  // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions

delay(first_duration);

#ifdef PHOTOS_WAITS
  delay(2000);
#endif

  // Move 5: bring down all tips
  move_all_leg(KEEP, KEEP, z_wings_down);
  // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions

  delay(second_duration);

  // Move 6 to 9: replace to default position
  if (lastmovement) {
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 6: rise all tips and replace to default position 
    move_all_leg(model->x_default, model->y_step, z_intermediary);
    // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions

#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 8: put down all tips 
    move_all_leg(KEEP, KEEP, model->z_default);
    // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions
    
#ifdef PHOTOS_WAITS
  delay(2000);
#endif
    // Move 9: Stand up
    stand(0);
  }
#ifdef PHOTOS_WAITS
  delay(5000);
#endif

}
/**************************************************/


/**************************************************/
void Motion::shuriken(uint16_t first_duration, uint16_t second_duration) {
//  current_speed = model->body_speed; // Set the movement speed for smooth surfaces
  current_speed = model->stand_sit_speed/2.0; //  Set movement speed for rugged surfaces

  // PB transmission => mémoire ?
  // Move 1-4 : twist the leg all together
//  legMove(R2, {45, 60, -50});
//  legMove(R1, {60, 25, -50});
//  legMove(L2, {35, 60, -50});
 // legMove(L1, {60, 25, -50}, true);
  // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions


  // Move 1-4 : twist the leg all together
  legMove(R2, {15, 60, -60});
  legMove(R1, {60, 0, -60});
  legMove(L2, {0, 60, -60});
  legMove(L1, {60, 0, -60}, true);
  // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions
  
  
  delay(first_duration);


  // Move 5-8 : put the leg back to default standing position
  move_all_leg(model->x_default, model->y_step, model->z_stand);

//  for (int i = 0; i < 4; i++) { // For each leg
//    legMove(i, {model->x_default, model->y_step, model->z_stand});
//  }
//  legWait(); // Wait for the servos to reach their position
  
  delay(second_duration);

}
/**************************************************/

/**************************************************/
void Motion::skater(uint16_t first_duration, uint16_t second_duration) {
  current_speed = model->leg_speed; // Set the movement speed

  int8_t z_up_pos = -25;
  uint8_t x_up_pos = 100;
  uint8_t y_up_pos = 70;

  for (int i = 0; i < 4; i++) {
    legMove(i, {model->x_default, model->y_step, model->z_stand}, true);
    legMove(i, {x_up_pos, y_up_pos, z_up_pos}, true);
    legMove(i, {model->x_default, model->y_step, model->z_stand}, true);
  }

}
/**************************************************/

/**************************************************/
void Motion::zouk(bool lastmovement, uint16_t first_duration, uint16_t second_duration, uint16_t movement_speed) {

  uint8_t y_one = 30;
  uint8_t y_two = 70;
  uint8_t x_one = 90;
  uint8_t x_two = 50;

  if (movement_speed < model->stand_sit_speed/1.6) {
    movement_speed = model->stand_sit_speed/1.6;
  } else if (movement_speed > model->leg_speed) {
    movement_speed = model->leg_speed;
  }
  current_speed = movement_speed; // Set the movement speed


  // Move 3: move the body forward
  legMove(R2, {model->x_default, y_one, model->z_stand});
  legMove(R1, {model->x_default, y_two, model->z_stand});
  legMove(L1, {model->x_default, y_one, model->z_stand});
  legMove(L2, {model->x_default, y_two, model->z_stand}, true);
  // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions

  delay(first_duration);

  // Move 3: move the body right
  legMove(R2, {x_one, model->y_step, KEEP});
  legMove(R1, {x_one, model->y_step, KEEP});
  legMove(L1, {x_two, model->y_step, KEEP});
  legMove(L2, {x_two, model->y_step, KEEP}, true);
  // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions
  delay(second_duration);

  
  // Move 3: move the body backward
  legMove(R2, {model->x_default, y_two, KEEP});
  legMove(R1, {model->x_default, y_one, KEEP});
  legMove(L1, {model->x_default, y_two, KEEP});
  legMove(L2, {model->x_default, y_one, KEEP}, true);
  // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions
  delay(first_duration);

  // Move 3: move the body left
  legMove(R2, {x_two, model->y_step, KEEP});
  legMove(R1, {x_two, model->y_step, KEEP});
  legMove(L1, {x_one, model->y_step, KEEP});
  legMove(L2, {x_one, model->y_step, KEEP}, true);
  // Perform all 4 orders at the same time and wait after the last move for the servos to reach their positions

  delay(second_duration);

  if (lastmovement) {
  // Starting position
      move_all_leg(model->x_default, KEEP, KEEP);
  }
}
/**************************************************/
#endif  // End of commented unused movements

/**************************************************/
#if 0
void Motion::walk_dominance(bool firstmovement, bool lastmovement, uint16_t movement_speed) {

  int8_t standing_pos = -90; 
  int8_t up_pos = -70;
  uint8_t y_high_step = 100;

  if (movement_speed < model->stand_sit_speed/2.0) {
    movement_speed = model->stand_sit_speed/2.0;
  } else if (movement_speed > model->leg_speed) {
    movement_speed = model->leg_speed;
  }
  current_speed = movement_speed; // Set the movement speed


  if(firstmovement) {
    move_all_leg(model->x_default, model->y_step, standing_pos);
  }

  legMove(R2, {KEEP, y_high_step, up_pos});
  legMove(R2, {KEEP, y_high_step, standing_pos}, true);

  current_speed = movement_speed/2.0; // Set the movement speed

  legMove(R2, {KEEP, model->y_step, standing_pos});
  legMove(R1, {KEEP, y_high_step, standing_pos});
  legMove(L1, {KEEP, 0, standing_pos});
  legMove(L2, {KEEP, y_high_step, standing_pos}, true);

  current_speed = movement_speed; // Set the movement speed

  legMove(R1, {KEEP, model->y_step, up_pos});
  legMove(R1, {KEEP, model->y_step, standing_pos},  true);
  
  legMove(L2, {KEEP, model->y_step, up_pos});
  legMove(L2, {KEEP, model->y_step, standing_pos},  true);

  legMove(L1, {KEEP, model->y_step, up_pos});
  legMove(L1, {KEEP, model->y_step, standing_pos},  true);

  if(lastmovement) {
    move_all_leg(KEEP, KEEP, model->z_stand);
  }

}
/**************************************************/
#endif  // End of commented unused movements (walk_dominance and all advanced moves)
