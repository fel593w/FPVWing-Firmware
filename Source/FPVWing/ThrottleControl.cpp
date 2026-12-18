// my_class.cpp
#include "ThrottleControl.h" // header in local directory
#include <Arduino.h> // header in standard library

using namespace Rc;
using namespace std;

// include the Functions libary
#include "Functions.h"

ThrottleControl::ThrottleControl(int TOT, float TOST, float TMSS){
  ThrottleOverdriveTime = ((float)TOT)/10.0;
  ThrottleOverdriveStartThrottle = TOST;
  ThrottleMaxStepSize = TMSS;
}

void ThrottleControl::SetTargetThrottle(float setting) {
  TargetThrottle = setting;
}

void ThrottleControl::update(){
  
  SmothendTrhottle = FWW::Step(SmothendTrhottle, TargetThrottle, ThrottleMaxStepSize);

  float thr = SmothendTrhottle;
    
  if (ThrottleOverdriveStartThrottle > 0.001f && ThrottleOverdriveTime > 0.001f) {

    // Throttle overdrive mode
    float throttleOverdriveDelta = thr - ThrottleOverdriveStartThrottle;
    throttleOverdriveOffcet += (throttleOverdriveDelta)/(ThrottleOverdriveStartThrottle*ThrottleOverdriveTime);
    if(thr < ThrottleOverdriveStartThrottle) {
        throttleOverdriveOffcet -= 0.001f;
    }

    throttleOverdriveOffcet = FWW::Clamp(throttleOverdriveOffcet, 0.0f, 1.0f);

    if(thr > ThrottleOverdriveStartThrottle){
      thr -= throttleOverdriveDelta * throttleOverdriveOffcet;
    }

  }

  thr = FWW::Clamp(thr, 0.0f, 1.0f);

  Throttle = thr;
    
  }

float ThrottleControl::GetThrottle(){
  return Throttle;
}
