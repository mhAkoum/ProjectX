#pragma once

#include "utils/vectors.h"
#include "motion.h"
#include "legcontroller.h"
#include "spider_model_sealk.h"
#include "trajectory.h"

// #include "LowPower.h"  // Commented out - using standard delay instead



class Body {

    public:
        Body(LegController& legController_, SpiderModel& model_) : legController(legController_), motionController{legController_}, model{model_} {
            motionController.setModel(&model);
        }
        /*
         * Initialize all legs with correct orientation (lambda functions)
         * and calibration value for the correction of the leg.
         * Calibration is based for {100, 70, 42}
         */
        void init(Vectorf corrections[4]) {

            auto angles0 = [](float angles[3]){
                //0 ou 3 / R2 et L2
                angles[0] = 90. + angles[0];  // servo_proximal_angle proximal angle of the leg
                angles[1] = 90. - angles[1]; // servo_median_angle median angle of the leg
                angles[2] = 90. - ( 90. - angles[2]);  // servo_distal_angle distal angle of the leg
            };

            auto angles1 = [](float angles[3]){
                // 1 ou 2 / R1 et L1
                angles[0] = 90. - angles[0];
                angles[1] = 90. + angles[1];
                angles[2] = 90. + ( 90. - angles[2]);
            };
            for (int i = 0; i < 4; i++) {
                int k = i * 3;
                int ids[] = {k + 0, k + 1, k + 2};
                legController.getLeg(i).init(ids, model.legs_lengths, (i == 0 || i == 3) ? angles0 : angles1);
                if (corrections)
                    legController.getLeg(i).correct(corrections[i]);
                else
                    legController.getLeg(i).correct();
            }
            motionController.initLegs();
        }

        /*
         * Execute a trajectory provided.
         * It will read the trajectory buffer and effectively execute the asked trajectory
         */
        void process(Trajectory& traj) {
            Path next;
            while (traj.getNext(next)) {
                for (int i = 0; i < next.number; ++i) {
                    switch (next.type) {
                        case Path::SIT:
                            motionController.sit(next.first_pose_duration);
                            break;
                        case Path::STAND:
                            motionController.stand(next.first_pose_duration);
                            break;
                        case Path::TURN_LEFT:
                            motionController.turn_left(i >= next.number-1);
                            break;
                        case Path::TURN_RIGHT:
                            motionController.turn_right(i >= next.number-1);
                            break;
                        case Path::CRAB_RIGHT:
                            motionController.crab_step_right(i >= next.number-1);
                            break;
                        case Path::CRAB_LEFT:
                            motionController.crab_step_left(i >= next.number-1);
                            break;
                        case Path::FORWARD:
                            motionController.step_forward();
                            break;
                        case Path::BACKWARD:
                            motionController.step_backward();
                            break;
                        default:
                            // Unsupported movement type - skip
                            break;
                    };
                    legController.process_orders();
                }
                delay(300);
            }
        }




    private:
        Motion motionController;
        SpiderModel& model;

    protected:
        LegController& legController;


};
