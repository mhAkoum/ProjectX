#pragma once

//#define RADIO 1

#if RADIO

#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
//#include <WiFiNINA.h>

enum orders
{
  LUMOS = 10,
  NOX,
  SIT,
  STAND,
  FORWARD,
  BACKWARD,
  TURN_LEFT,
  TURN_RIGHT,
  SAY_HELLO,
  CRAB_LEFT,
  CRAB_RIGHT,
  RAVE,
  FLEX,
  APPLAUD_WAVE,
  APPLAUD_SYM,
  TAP_LEG,
  SPUTNIK,
  SCRATCH,
  PLS,
  WINGS,
  BOLTING,
  DONE
};

struct Data_Package {
  String code;
  int n;
};

class Radio {
public:
  static void init();
  static bool process(Trajectory &trajectory, Body &body);
private:
  inline static const uint64_t pipe = 0xE8E8E800E1LL;
  inline static RF24 radio = RF24(9, 10); // CE, CSN
};

#endif
