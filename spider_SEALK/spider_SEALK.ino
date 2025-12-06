#define STANDALONE 0
#define WIFI 1
#define RADIO 2
#define SERIAL_COMM 3

/********************************************** 
 *** SET THE VERSION OF SEALK YOU ARE USING ***
 **********************************************/
 #define SEALK SERIAL_COMM
/**********************************************/

#include <Arduino.h>
#include "corrections.h"
#include "motors.h"
#include "legcontroller.h"
#include "body.h"
#include "trajectory.h"

#if SEALK == WIFI 
  #include "wifi.h"
#elif SEALK == RADIO
  #include "radio.h"
#elif SEALK == SERIAL_COMM
  #include "serial_comm.h"
#endif


// List of servo pins connected to the Arduino
// Hip / Femur / Tibia
int servo_pin[12] = {
  4, 2, 3,     // Leg R2
  7, 5, 6,     // Leg R1
  16, 14, 15,  // Leg L1
  19, 17, 18   // Leg L2
};

// Motors controller
Motors motors;

// On choisit le modèle d'arraignée (toutes les dimensions)
SpiderSEALK model;

// SEALK Spider have 4 legs with 3 axis (hip, femur and tibia) 
LegController legController{ motors };
Body body(legController, model);

// L'object qui gère et stock la trajectoire
Trajectory trajectory;




void setup() {
  // Open a serial communication channel
  Serial.begin(115200);
  Serial.println(F("SEALK Start"));
  // Attach the pin to control the servo
  motors.attachServo(servo_pin);  
  motors.setLimits(limits);  
  // Init leg position at neutral (applying the calibration value)
#if BUILDING
  legController.building_pos();
#else 
  body.init(corrections);
#endif

  // Put a little delay before accepting ordering
  delay(1000);

//  Serial.print(F("Taille de x : ")); Serial.println(sizeof(x));


#if SEALK == WIFI 
  Serial.println(F("WIFI_USED"));
  Wifi::init();
#elif SEALK == RADIO
  Serial.println(F("RADIO_USED"));
  Radio::init();
#elif SEALK == SERIAL_COMM
  Serial.println(F("SERIAL_COMM_USED"));
  SerialComm::init();
#elif !BUILDING and !CALIBRATION
  Serial.println(F("BARE_VERSION_USED"));
  trajectory.setup();
#endif


}

// Calibration
#if CALIBRATION
void loop() {
  Vectorf target = default_position;
  Vectorf offset = { 0, 0, model.z_offset };
  target += offset;
  for (uint8_t i = 0; i < 4; i++) {
    legController.addPosition({ Order::POS, i, 10000, target });
    legController.addPosition({ Order::WAIT });
  }
  legController.process_orders();
  delay(1000);
}
#elif BUILDING

void loop() {
  legController.building_pos();
}

#else

// Marche
void loop() {
  trajectory.reset();  //Reset counter to 0
#if SEALK == WIFI 
  Serial.println("WIFI PROCESS");
  while(Wifi::process(trajectory))   body.process(trajectory);
//;
#elif SEALK == RADIO
  while(Radio::process(trajectory, body));
#elif SEALK == SERIAL_COMM
  // Process serial commands
  while(SerialComm::process(trajectory, body)) {
    body.process(trajectory);
    legController.process_orders();
    delay(10);  // Small delay to prevent overwhelming the system
  }
  // Execute any remaining trajectory
  body.process(trajectory);
  legController.process_orders();
  return;  // Exit loop if DONE command received
#endif
  // Serial.println(F("Body process"));  // Commented to save space
  body.process(trajectory);
  legController.process_orders();
//  while (1);
}
#endif

/* //Mouvement
   void loop()
   {

   for (int i = 0; i < 4; i++) {
   legController.addPosition({Order::POS, i, 1000, {100, 80, 15}});
   }

   float speed = 200;
   legController.addPosition({Order::POS, 0, speed, {140, 10, -27}});
   legController.addPosition({Order::WAIT});
   legController.addPosition({Order::POS, 0, speed, {90, 10, -27}});
   legController.addPosition({Order::WAIT});
   legController.addPosition({Order::POS, 0, speed, {90, 80, -27}});
   legController.addPosition({Order::WAIT});

   legController.process_orders();
   delay(1000);
   }

// */
