#include "wifi.h"

#if (defined(ARDUINO_NANO_RP2040_CONNECT))


IPAddress ip(192, 168, 4, 86);

bool parseAndQueue(String command, Trajectory& traj) {
  String code;
  int n = 1;
  int i;
  for (i = 1; i < command.length(); i++) {
    if (command[i] == '/') {
      code = command.substring(1, i);
      break;
    }
  }
  if (i == command.length())
    code = command.substring(1, i);
  else
    n = command.substring(i + 1, command.length()).toInt();

  if (code.equals("LUMOS")) {
    digitalWrite(LEDR, HIGH);
  }
  if (code.equals("NOX")) {
    digitalWrite(LEDR, LOW);
  }
  if (code.equals("SIT")) {
    traj.sit(0);
  }
  if (code.equals("STAND")) {
    traj.stand(0);
  }
  if (code.equals("FORWARD")) {
    traj.step_forward(n);
  }
  if (code.equals("BACKWARD")) {
    traj.step_backward(n);
  }
  if (code.equals("TURN_LEFT")) {
    traj.turn_left(n);
  }
  if (code.equals("TURN_RIGHT")) {
    traj.turn_right(n);
  }
  if (code.equals("SAY_HELLO")) {
    traj.say_hello(n, 0, 0, 0);
  }
  if (code.equals("CRAB_LEFT")) {
    traj.crab_step_left(n);
  }
  if (code.equals("CRAB_RIGHT")) {
    traj.crab_step_right(n);
  }
  if (code.equals("RAVE")) {
    traj.rave(n, 0, 0);
  }
  if (code.equals("FLEX")) {
    traj.flex(n, 0, 0);
  }
  if (code.equals("APPLAUD_WAVE")) {
    traj.applaud_wave(n, 0, 0);
  }
  if (code.equals("APPLAUD_SYM")) {
    traj.applaud_sym(n, 0, 0);
  }
  if (code.equals("TAP_LEG")) {
    traj.tap_leg(n, 0, 0, 0);
  }
  if (code.equals("SPUTNIK")) {
    traj.sputnik(n);
  }
  if (code.equals("SCRATCH")) {
    traj.scratch(n);
  }
  if (code.equals("PLS")) {
    traj.pls(n);
  }
  if (code.equals("WINGS")) {
    traj.wings(n, 0, 0);
  }
  if (code.equals("BOLTING")) {
    traj.bolting(n);
  }
  if (code.equals("DONE")) {
    return false;
  }
  return true;
}

void Wifi::init() {
  WiFi.setHostname(HOSTNAME);
  WiFi.config(ip);
  int status = WL_IDLE_STATUS;
  
  // check for the WiFi module:
  if (WiFi.status() == WL_NO_MODULE) {
    Serial.println("Communication with WiFi module failed!");
    // don't continue
    while (true);
  }
  
  String fv = WiFi.firmwareVersion();
  if (fv < WIFI_FIRMWARE_LATEST_VERSION) {
    Serial.println("Please upgrade the firmware");
  }

  // print the network name (SSID);
  Serial.print("Creating access point named: ");
  Serial.println(WF_SSID);

  // attempt to connect to WiFi network:
  while (status != WL_CONNECTED) {
    Serial.print("Attempting to connect to Network named: ");
    Serial.println(WF_SSID); // print the network name (SSID);

    // Connect to WPA/WPA2 network. Change this line if using open or WEP network:
    status = WiFi.begin(WF_SSID, PASS);
    // wait 10 seconds for connection:
    delay(10000);
  }
  server.begin();                           // start the web server on port 80

  Serial.print("SSID: ");
  Serial.println(WiFi.SSID());

  // print your board's IP address:
  IPAddress ip = WiFi.localIP();
  Serial.print("IP Address: ");
  Serial.println(ip);

  // print the received signal strength:
  long rssi = WiFi.RSSI();
  Serial.print("signal strength (RSSI):");
  Serial.print(rssi);
  Serial.println(" dBm");
  // print where to go in a browser:
  Serial.print("To see this page in action, open a browser to http://");
  Serial.println(ip);
  
/*  // attempt to connect to WiFi network:
  while (status != WL_CONNECTED) {
    Serial.print("Attempting to connect to SSID: ");
    Serial.println(SSID);
    status = WiFi.begin(SSID, PASS);
    Serial.println(status);
    delay(8000);
  }*/
//  server.begin();  // start the web server on port 80
  Serial.println("Server started");
  Serial.println(WiFi.localIP());
}


bool Wifi::process(Trajectory& traj) {
  bool received = false;
  WiFiClient client = server.available();  // listen for incoming clients
  if (client) {                            // if you get a client,
    String currentLine = "";               // make a String to hold incoming data from the client
    while (client.connected()) {           // loop while the client's connected
      if (client.available()) {            // if there's bytes to read from the client,
        char c = client.read();            // read a byte, then
        if (c == '\n') {                   // if the byte is a newline character
          if (currentLine.length() == 0) {
            // HTTP headers always start with a response code (e.g. HTTP/1.1 200 OK)
            // and a content-type so the client knows what's coming, then a blank line:
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println();
            // The HTTP response ends with another blank line:
            client.println();
            // break out of the while loop:
            break;
          } else {  // if you got a newline, then clear currentLine:
            currentLine = "";
          }
        } else if (received && c == ' ') {
          return parseAndQueue(currentLine, traj);
        } else if (c != '\r') {  // if you got anything else but a carriage return character,
          currentLine += c;      // add it to the end of the currentLine
        }

        //Serial.println(currentLine);
        if (currentLine.endsWith("GET ")) {
          currentLine = "";
          received = true;
        }
      }
    }
    // close the connection:
    client.stop();
  }
  return true;
}

#endif 
