#pragma once
#include <Arduino.h>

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


#define TRAJ_MAX_LENGTH 60

struct Path {
enum:uint8_t{SIT, STAND, FORWARD, BACKWARD, TURN_LEFT, TURN_RIGHT,  SAY_HELLO, CRAB_LEFT, CRAB_RIGHT, RAVE, FLEX, APPLAUD_WAVE, APPLAUD_SYM, TAP_LEG, SPUTNIK, SCRATCH,  PLS, WINGS, BOLTING, SHURIKEN, SKATER, ZOUK, WALK_DOMINANCE, DSLEEP} type;
     uint8_t number; //Repeat number of order
     uint16_t first_pose_duration;
     uint16_t second_pose_duration;
     uint8_t leg_id;     
     uint16_t movement_speed;     
};

class Trajectory {
    public:


        /*
         * Method to add high level orders to the array
         */
        void setup();


        /*
         * Reset the counter of the current processing order
         */
        void reset() {
            cur_index = 0;
        };



        void sit(uint16_t t)                      { addTraj({Path::SIT,         1,  t, 0, 0, 0}); }
        void stand(uint16_t t)                    { addTraj({Path::STAND,       1,  t, 0, 0, 0}); }
        void step_forward(uint8_t n)    { addTraj({Path::FORWARD,     n,  0, 0, 0, 0}); }
        void step_backward(uint8_t n)   { addTraj({Path::BACKWARD,    n,  0, 0, 0, 0}); }
        void turn_left(uint8_t n)       { addTraj({Path::TURN_LEFT,   n,  0, 0, 0, 0}); }
        void turn_right(uint8_t n)      { addTraj({Path::TURN_RIGHT,  n,  0, 0, 0, 0}); }

        void crab_step_left(uint8_t n)  { addTraj({Path::CRAB_LEFT,   n,  0, 0, 0, 0}); }
        void crab_step_right(uint8_t n) { addTraj({Path::CRAB_RIGHT,  n,  0, 0, 0, 0}); }        
        void sputnik(uint16_t t)        { addTraj({Path::SPUTNIK,     1, t, 0, 0, 0}); }
        void scratch(uint16_t t)        { addTraj({Path::SCRATCH,     1,  t, 0, 0, 0}); }
        void pls(uint16_t t)            { addTraj({Path::PLS,         1,  t, 0, 0, 0}); }
        void bolting(uint16_t  t, uint8_t leg)       { addTraj({Path::BOLTING,     1,  t, 0, leg, 0}); }
        void walk_dominance(uint8_t n, uint16_t s)             { addTraj({Path::WALK_DOMINANCE, n,  0, 0, 0, s}); }
        void rave(uint8_t n, uint16_t t1, uint16_t t2)         { addTraj({Path::RAVE,         n,  t1, t2, 0, 0}); }
        void flex(uint8_t n, uint16_t t1, uint16_t t2)         { addTraj({Path::FLEX,         n,  t1, t2, 0, 0}); }
        void applaud_wave(uint8_t n, uint16_t t1, uint16_t t2) { addTraj({Path::APPLAUD_WAVE, n,  t1, t2, 0, 0}); }
        void applaud_sym(uint8_t n, uint16_t t1, uint16_t t2)  { addTraj({Path::APPLAUD_SYM,  n,  t1, t2, 0, 0}); }
        void wings(uint8_t n, uint16_t t1, uint16_t t2)        { addTraj({Path::WINGS,        n,  t1, t2, 0, 0}); }
        void shuriken(uint8_t n, uint16_t t1, uint16_t t2)     { addTraj({Path::SHURIKEN,     n,  t1, t2, 0, 0}); }
        void skater(uint8_t n, uint16_t t1, uint16_t t2)       { addTraj({Path::SKATER,       n,  t1, t2, 0, 0}); }
        void zouk(uint8_t n, uint16_t t1, uint16_t t2, uint16_t s)        { addTraj({Path::ZOUK,         n,  t1, t2, 0, s}); }
        void say_hello(uint8_t n, uint16_t t1, uint16_t t2, uint8_t leg)  { addTraj({Path::SAY_HELLO,  n,  t1, t2, leg, 0}); }
        void tap_leg(uint8_t n, uint16_t t1, uint16_t t2, uint8_t leg)    { addTraj({Path::TAP_LEG,    n,  t1, t2, leg, 0}); }
        void deep_sleep(uint16_t t)       { addTraj({Path::DSLEEP,     1,  t, 0, 0, 0}); }
        
        /*
         * Util function to add a node to the trajectory
         * next - path order to enqueue
         */
        void addTraj(Path next) {
            if (traj_length >= TRAJ_MAX_LENGTH)
                return;

            traj[traj_length].type = next.type;
            traj[traj_length].number = next.number;
            traj[traj_length].first_pose_duration = next.first_pose_duration;
            traj[traj_length].second_pose_duration = next.second_pose_duration;
            traj[traj_length].leg_id= next.leg_id;
            traj[traj_length].movement_speed= next.movement_speed;
            traj_length++;
        }

        /*
         * Get next order to execute to process the trajectory
         */
        bool getNext(Path& next) {
            if (cur_index < traj_length) {
                next.type = traj[cur_index].type;
                next.number = traj[cur_index].number;
                next.first_pose_duration = traj[cur_index].first_pose_duration;
                next.second_pose_duration = traj[cur_index].second_pose_duration;
                next.leg_id= traj[cur_index].leg_id;
                next.movement_speed= traj[cur_index].movement_speed;
                cur_index++;
                return true;
            }
            return false;
        }

    private:
        Path traj[TRAJ_MAX_LENGTH];
        short traj_length;
        short cur_index;
};
