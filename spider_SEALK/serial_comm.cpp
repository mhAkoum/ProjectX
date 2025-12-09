#include "serial_comm.h"
#include "trajectory.h"
#include "body.h"

void SerialComm::init() {
  // Serial is already initialized in setup() at 115200 baud
  Serial.println(F("SERIAL_COMM_READY"));
  Serial.println(F("Waiting for commands..."));
}

String SerialComm::readSerialLine() {
  String line = "";
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (line.length() > 0) {
        return line;
      }
    } else {
      line += c;
    }
  }
  return "";
}

bool SerialComm::parseAndQueue(String command, Trajectory& traj) {
  command.trim();  // Remove whitespace
  if (command.length() == 0) {
    return true;
  }

  // Parse command format: "COMMAND" or "COMMAND n"
  // Examples: "FORWARD", "FORWARD 2", "TURN_LEFT 1", "STOP"
  
  int spaceIndex = command.indexOf(' ');
  String code;
  int n = 1;  // Default repeat count
  
  if (spaceIndex > 0) {
    code = command.substring(0, spaceIndex);
    String param = command.substring(spaceIndex + 1);
    param.trim();
    n = param.toInt();
    if (n <= 0) n = 1;  // Ensure valid count
  } else {
    code = command;
  }
  
  code.toUpperCase();  // Make case-insensitive
  
  // Map commands to trajectory functions
  if (code.equals("FORWARD")) {
    traj.step_forward(n);
    Serial.print(F("OK: FORWARD "));
    Serial.println(n);
  }
  else if (code.equals("BACKWARD")) {
    traj.step_backward(n);
    Serial.print(F("OK: BACKWARD "));
    Serial.println(n);
  }
  else if (code.equals("TURN_LEFT")) {
    traj.turn_left(n);
    Serial.print(F("OK: TURN_LEFT "));
    Serial.println(n);
  }
  else if (code.equals("TURN_RIGHT")) {
    traj.turn_right(n);
    Serial.print(F("OK: TURN_RIGHT "));
    Serial.println(n);
  }
  else if (code.equals("CRAB_LEFT")) {
    traj.turn_right(n);
    Serial.print(F("OK: CRAB_LEFT"));
    Serial.println(n);
  }
  else if (code.equals("CRAB_RIGHT")) {
    traj.turn_right(n);
    Serial.print(F("OK: CRAB_RIGHT"));
    Serial.println(n);
  }
  else if (code.equals("SIT")) {
    traj.sit(0);
    Serial.println(F("OK: SIT"));
  }
  else if (code.equals("STAND")) {
    traj.stand(0);
    Serial.println(F("OK: STAND"));
  }
  else if (code.equals("STOP") || code.equals("NO_TAG")) {
    // Stop command - do nothing, just acknowledge
    Serial.println(F("OK: STOP"));
    return true;  // Continue processing
  }
  else if (code.equals("DONE")) {
    Serial.println(F("OK: DONE"));
    return false;  // Stop processing
  }
  else {
    Serial.print(F("ERROR: "));
    Serial.println(code);
    return true;  // Continue despite error
  }
  
  return true;
}

bool SerialComm::process(Trajectory& trajectory, Body& body) {
  if (Serial.available() > 0) {
    String command = readSerialLine();
    if (command.length() > 0) {
      return parseAndQueue(command, trajectory);
    }
  }
  return true;  // Continue processing
}

