#pragma once

#include "body.h"
#include "trajectory.h"

class SerialComm {
public:
  static void init();
  static bool process(Trajectory& trajectory, Body& body);
  
private:
  static bool parseAndQueue(String command, Trajectory& traj);
  static String readSerialLine();
};

