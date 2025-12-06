#pragma once

#include "utils/vectors.h"

#include "spider_model_sealk.h"
#include "legcontroller.h"


class Motion {
    public:

        Motion(LegController& legController_);

        void setModel(SpiderModel* model_){
            model = model_;
        }

        //void path(const Vectorf& direction, const Vectorf& attitude) override;
        
        /*
         * Initialize legs current position and compute turn points
         */
        void initLegs();

        /*
         * Compute leg positions to turn left
         * lastmovement - if true, will finish with leg at center position,
         * otherwise, will keep leg at turn position
         */
        void turn_left(bool lastmovement = true);

        /*
         * Compute leg positions to turn left
         * lastmovement - if true, will finish with leg at center position,
         * otherwise, will keep leg at turn position
         */
        void turn_right(bool lastmovement = true);

        /*
         * Compute positions to go forward
         */
        void step_forward();
        /*
         * Compute positions to go backward
         */
        void step_backward();
        
        /**
         * @brief 
         * say hello with the leg `leg` with `hello_count` iteration.
         */
        void say_hello(bool firstmovement = false, bool lastmovement = true, uint16_t first_duration = 0, uint16_t second_duration = 0, uint8_t leg_id = 0);


        /*
         * Compute positions to sit
         */
        void sit(uint16_t duration = 0);
        /*
         * Compute positions to stand
         */
        void stand(uint16_t duration = 0);

        /**
         * Rave movement inspired from the crab rave.
         */
        void rave(bool firstmovement = false, bool lastmovement = true, uint16_t first_duration = 0, uint16_t second_duration = 0);

        void crab_step_left();

        void crab_step_right();
        
        /*
        * Make the spider bump the ground
        */
        void flex(uint16_t first_duration = 0, uint16_t second_duration = 0);

    
        void applaud_wave(uint16_t first_duration = 0, uint16_t second_duration = 0);
        void applaud_sym(uint16_t first_duration = 0, uint16_t second_duration = 0);
        void tap_leg(uint16_t first_duration = 0, uint16_t second_duration = 0, uint8_t leg_id = 0);
        void sputnik(uint16_t duration = 2000);
        void scratch(uint16_t duration = 2000);
        void pls(uint16_t duration = 2000);
        void bolting(uint16_t duration = 2000, uint8_t leg_id = 0);
        void wings(bool firstmovement = false, bool lastmovement = true, uint16_t first_duration = 0, uint16_t second_duration = 0);
        void shuriken(uint16_t first_duration = 0, uint16_t second_duration = 0);
        void skater(uint16_t first_duration = 0, uint16_t second_duration = 0);
        void zouk(bool lastmovement = true, uint16_t first_duration = 0, uint16_t second_duration = 0, uint16_t movement_speed = 500);
        void walk_dominance(bool firstmovement = false, bool lastmovement = true, uint16_t movement_speed = 500);

        
        
        
    private:
        Vectorf turn0;
        Vectorf turn1;
        LegController& legController;
        SpiderModel* model;

        float current_speed;
        int last_moved_leg;

        /*
         * apply default position orders
         * @param wait: should all leg go to default position one by one
         */
        void default_pos();
//        void default_pos(bool wait = false);


        /*
         * Sugar syntax to call the legcontroller to add the correct order for the leg
         * index - the index of desired leg
         * pos - the position to go
         * wait - should the spider wait for this leg to go to this position before executing next orders
         */
        void legMove(int index, Vectorf pos, bool wait = false);
        /*
         * Sugar syntax to call the legcontroller to force a wait instruction
         * This will force the controller to wait for all previous orders to complete before assigning new orders
         */
        void legWait();

        void move_all_leg(int16_t x, int16_t y, int16_t z);


};
