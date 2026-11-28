// my_class.cpp
#include "ControlSurface.h" // header in local directory
#include <Arduino.h> // header in standard library

using namespace Rc;
using namespace std;

// include the Functions libary
#include "Functions.h"

void ControlSurface::setup(int pin, int MinRange, int MaxRange, bool Reverse){
    Serial.print("Setting up control surface");

    Serial.print("\t Max:");
    Serial.print(MaxRange);
    Serial.print("  \t Min:");
    Serial.print(MinRange);
    
    maxRange = MaxRange;
    minRange = MinRange;

    reverse = Reverse;

    servo.write((maxRange+minRange)/2);
    
    Serial.print("  \t Pin:");
    Serial.print(pin);
    servo.attach(pin);
    servo.write((maxRange+minRange)/2);
    Serial.print("\n");
}

void ControlSurface::WriteRaw(int angle){
   
    Serial.print(" \t Angle ");
    Serial.print(angle);
    Serial.print("\n");
    
    servo.write(angle); 
}

void ControlSurface::Write(float Setting){
  
  Serial.print("Setting control surface To ");
  Serial.print(Setting);

  if (reverse){
    Setting = -Setting;
  }
  
  int angle = FWW::mapf(Setting, -1, 1, minRange, maxRange);
  WriteRaw(angle);
  
}
