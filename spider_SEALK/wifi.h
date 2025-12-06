
#pragma once

#if (defined(ARDUINO_NANO_RP2040_CONNECT))

#include "body.h"
#include "trajectory.h"

#include <WiFiNINA.h>

// Your network SSID and password
//#define SSID "YOURSSID"
//#define PASS "YOURPASS"
#define WF_SSID "YOURSSID"
#define PASS "YOURPASS"


#define HOSTNAME "SEALK_cyan"

class Wifi {
public:
  static void init();
  static bool process(Trajectory &traj);

private:
  inline static WiFiServer server = WiFiServer(80);
};
#endif
