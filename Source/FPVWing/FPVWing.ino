
// include the Servo library
//#include <ESP32Servo.h>
// include the RcReceverRadio libary
//#include <AlfredoCRSF.h>
#include "Radio.h"
#include "ControlSurface.h"
#include "Prop.h"
#include "ThrottleControl.h"
#include "MapLink.h"
#include "Link.h"
#include "MultiAxisLink.h"

//Rc::ControlSurface YawSurface;
//Rc::ControlSurface PitchSurface;
Rc::ControlSurface LeftSurface;
Rc::ControlSurface RightSurface;
Rc::Prop MainProp;
Rc::RadioRecever Radio;

// NEEDS A NEW 2 AXIS MAPER
Rc::MultiAxisLink PitchRollLink;
FWW::Link LeftElveronLink = { LeftSurface, -1, 1 };
FWW::Link RightElveronLink = { RightSurface, 1, -1 };

Rc::ThrottleControl Throttle;

float pitchInput() { return Radio.getChannelNtP(2); }
float rollInput() { return Radio.getChannelNtP(1); }
float yawInput() { return Radio.getChannelNtP(4); }
float throttleInput() { return Radio.getChannelP(3); }

bool armedInput() { return Radio.getChannelActive(5); }

bool ArmThrottleCheck = false;
bool isArmed = false;

void setup() {

  // ## SERIAL ##
  Serial.begin(115200); // open a serial connection to your computer
  delay(3000);
  Serial.print("Starting\n");

  // ## RADIO ##
  Radio.setup(20,21);

  // ## CONTROL SURFACES ##
  LeftSurface.setup(3, 45, 155, false);
  RightSurface.setup(4, 0, 105, true);
  
  PitchRollLink.setup(-1, 1);
  PitchRollLink.Link(LeftElveronLink, 0, -1, 1);
  PitchRollLink.Link(RightElveronLink, 0, 1, 1);
  
  // ## TAIL ##
  // OPTINAL LATER
  //PitchSurface.setup(2, 0, 180, true);
  //YawSurface.setup(6, 0, 90, true);

  // ## PROPS ##
  MainProp.setup(5, 1000);
  Throttle.setup(3000, 0.85, 0.01);

  // delay for components to setup (default: 3seconds)
  delay(3000);
}

void loop() {
  // Updates radio
  Radio.update();

  // Checks Arming for the armed surfaces
  CheckArming();
 
  // ## CONTROL SURFASES ##
  PitchRollLink.Write(rollInput(), pitchInput());
  //PitchSurface.Write(pitchInput());
  //YawSurface.Write(yawInput());

  // ## PROP ##
  Throttle.SetTargetThrottle(throttleInput());
  Throttle.update();
  MainProp.Write(isArmed * Throttle.GetThrottle()); // Only turns on when armed

  // Update speed (default: ~100ticks per second)
  delay(10);
}

void CheckArming(){
  // Check for conection
  //if (!Radio.isActive()){
  //  Disarm();
  //  return;
  //}
  // Check if it should arm it or disarm it
  if(armedInput()){
    // Target is to arm
    if(!isArmed && safeToArm()){ // checks if it is able to arm
      Arm();
    }
  } else {
    // Target is to disarm
    if(isArmed){ // checks if it needs to disarm
      Disarm();
    }
    armChecks(); // checks only set when disarmed 
  }
}

void Arm(){
  isArmed = true;
}

void Disarm(){
  isArmed = false;
}

// Sets checks
void armChecks(){
  ArmThrottleCheck = (throttleInput() < 0.1);
}

// Checks if the checks are active
bool safeToArm(){
  if (!ArmThrottleCheck){
    return false;
  }

  return true;
}
