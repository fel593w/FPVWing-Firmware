// my_class.cpp
#include "Prop.h" // header in local directory
#include <Arduino.h> // header in standard library

using namespace Rc;
using namespace std;

// include the Functions libary
#include "Functions.h"

void Prop::Setup(int pin, int MaxSpeed){
  Serial.print("Setting up prop");

  Serial.print("\t Max:");
  Serial.print(MaxSpeed);

    
  maxSpeed = MaxSpeed + 1000;
    
  Serial.print("  \t Pin:");
  Serial.print(pin);
  servo.attach(pin);
  Serial.print("\n");

  servo.writeMicroseconds(1000);

  // Arming
  delay(2000);
}

void Prop::Write(float Setting){
  Serial.print("Setting prop To ");
  Serial.print(Setting);
  
  int speed = FWW::mapf(Setting, 0, 1, 1000, maxSpeed);
  Serial.print(" \t Speed ");
  Serial.print(speed);
  Serial.print("\n");
  
  servo.writeMicroseconds(speed);
}
