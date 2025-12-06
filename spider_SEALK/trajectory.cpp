#include "trajectory.h"

/* Basic moves */
/*
  stand(0); // hold the pose n ms
  sit(0); // hold the pose n ms

  step_forward(2); 
  step_backward(2);

  turn_left(2);
  turn_right(2);
*/


void Trajectory::setup() {
  
  stand(0); // hold the pose n ms

  // Put your code here


/*---------- Rodage ----------*/
/*  step_forward(20); 
  deep_sleep(30);
  step_backward(20);
  deep_sleep(60);

  turn_left(20);
  deep_sleep(30);
  turn_right(20);
  deep_sleep(60);

  crab_step_left(20); // repeat step n times 
  deep_sleep(30);
  crab_step_right(20); // repeat step n times 

    step_forward(20); 
  deep_sleep(30);
  step_backward(20);
  deep_sleep(60);

  turn_left(20);
  deep_sleep(30);
  turn_right(20);
  deep_sleep(60);

  crab_step_left(20); // repeat step n times 
  deep_sleep(30);
  crab_step_right(20); // repeat step n times 

  step_forward(20); 
  deep_sleep(30);
  step_backward(20);
  deep_sleep(60);

  turn_left(20);
  deep_sleep(30);
  turn_right(20);
  deep_sleep(60);

  crab_step_left(20); // repeat step n times 
  deep_sleep(30);
  crab_step_right(20); // repeat step n times 
  */
/*----------------------------*/

/*---------- JPO STAND DEMO ----------*/
/*
  step_forward(20); 
  deep_sleep(120);
  step_backward(20);
  deep_sleep(300);

  turn_left(20);
  deep_sleep(120);
  turn_right(20);
  deep_sleep(300);

  crab_step_left(20); // repeat step n times 
  deep_sleep(120);
  crab_step_right(20); // repeat step n times 
  deep_sleep(300);

*/
/*----------------------------*/


// Test Calib on stand / sit
//stand(2000);
//sit(2000);  
  

/*---------- JPO DANCE DEMO ----------*/
///*
  // Spider 2
//  deep_sleep(300);


  step_forward(2); 
  step_backward(2);

  turn_left(2);
  turn_right(2);

  crab_step_left(2); // repeat step n times 
  crab_step_right(2); // repeat step n times 


  rave(4, 0, 0); // repeat move n times, hold the first pose n ms, hold the second pose n ms 
  say_hello(4, 0, 0, 0); // repeat move n times, hold the first pose n ms, hold the second pose n ms, leg ID (0,1,2 or 3)
   
  flex(4, 0, 0); // repeat move n times, hold the first pose n ms, hold the second pose n ms 
  applaud_wave(4, 0, 0); // repeat move n times, hold the first pose n ms, hold the second pose n ms 
  applaud_sym(4, 0, 0);  // repeat move n times, hold the first pose n ms, hold the second pose n ms 

  tap_leg(4, 0, 0, 0); // repeat move n times, hold the first pose n ms, hold the second pose n ms, leg ID (0,1,2 or 3)      

  scratch(2000); // hold the pose n ms       
  pls(2000);  // hold the pose n ms      

  bolting(1000, 0); // hold the pose n ms      
  sputnik(2000);  // hold the pose n ms
  wings(4, 0, 0);  // repeat move n times, hold the first pose n ms, hold the second pose n ms 

  shuriken(2, 100, 50); // repeat move n times, hold the first pose n ms, hold the second pose n ms
  skater(4, 100, 100); // repeat move n times, hold the first pose n ms, hold the second pose n ms
  zouk(3, 0, 100, 313); // repeat move n times, hold the first pose n ms, hold the second pose n ms, set the speed of the leg movements (min model->stand_sit_speed/1.6 --> max model->leg_speed)
 // walk_dominance(2, 500); // repeat move n times, set the speed of the leg movements (min model->stand_sit_speed/2.0 --> max model->leg_speed)
 // step_backward(2);


  // Spider 1
  deep_sleep(480);

  // Spider 2
//  deep_sleep(180);

  // INFO
  // Sequence 1'47''
  // 1' Araignée 1 1/2
  // 2' Araignée 1 2/2
  // 3' Pause
  // 4' Pause
  // 5' Pause
  // 6' Araignée 2 1/2
  // 7' Araignée 2 2/2
  // 8' Pause
  // 9' Pause
  // 10' Pause
  // 11' Araignée 1 1/2 (8' pause)
  // 12' Araignée 1 2/2
  // 13' Pause
  // 14' Pause
  // 15' Pause
  // 16' Araignée 2 1/2
  // 17' Araignée 2 2/2
//*/

/*----------------------------*/
  
  sit(0); // hold the pose n ms
}

/* Advanced moves */

/*
  crab_step_left(2); // repeat step n times 
  crab_step_right(2); // repeat step n times 

  rave(4, 0, 0); // repeat move n times, hold the first pose n ms, hold the second pose n ms 
  say_hello(4, 0, 0, 0); // repeat move n times, hold the first pose n ms, hold the second pose n ms, leg ID (0,1,2 or 3)
   
  flex(4, 0, 0); // repeat move n times, hold the first pose n ms, hold the second pose n ms 
  applaud_wave(4, 0, 0); // repeat move n times, hold the first pose n ms, hold the second pose n ms 
  applaud_sym(4, 0, 0);  // repeat move n times, hold the first pose n ms, hold the second pose n ms 

  tap_leg(4, 0, 0, 0); // repeat move n times, hold the first pose n ms, hold the second pose n ms, leg ID (0,1,2 or 3)      

  scratch(2000); // hold the pose n ms       
  pls(2000);  // hold the pose n ms      
  bolting(1000, 1); // hold the pose n ms, leg id (0 OR 1)      
  sputnik(2000);  // hold the pose n ms
  wings(4, 0, 0);  // repeat move n times, hold the first pose n ms, hold the second pose n ms 

  shuriken(2, 100, 50); // repeat move n times, hold the first pose n ms, hold the second pose n ms
  skater(4, 100, 100); // repeat move n times, hold the first pose n ms, hold the second pose n ms
  zouk(3, 0, 100, 313); // repeat move n times, hold the first pose n ms, hold the second pose n ms, set the speed of the leg movements (min model->stand_sit_speed/1.6 --> max model->leg_speed)
  walk_dominance(2, 500); // repeat move n times, set the speed of the leg movements (min model->stand_sit_speed/2.0 --> max model->leg_speed)

  deep_sleep(2000); // Deep sleep during n seconds


*/
