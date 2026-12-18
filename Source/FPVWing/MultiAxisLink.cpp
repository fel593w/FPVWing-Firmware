// my_class.cpp
#include "MultiAxisLink.h" // header in local directory
#include <iostream> // header in standard library
#include <Arduino.h> // header in standard library

using namespace Rc;
using namespace std;

// include the Functions libary
#include "Functions.h"
#include "Link.h"

void MultiAxisLink::setup(float minValue, float maxValue){
  Serial.print("Setting up Multi Axis Link");
  
  Serial.print("\t Min:");
  Serial.print(minValue);
  Serial.print("\t Max:");
  Serial.print(maxValue);

  MaxValue = maxValue;
  MinValue = minValue;
}

void MultiAxisLink::Write(float SettingX, float SettingY){
  for (int i = 0; i < MAX_LINK_AMOUNT; i++) {
    if (!(_Links[i]))
      continue;
    float outputValue = FWW::mapf((SettingX * CopelingsX[i]) + (SettingY * CopelingsY[i]), 
      MinValue, MaxValue, 
      _Links[i]->MinimumMap, _Links[i]->MaximumMap);
        
    _Links[i]->WriteFunction.Write(outputValue);
  }
}
void MultiAxisLink::Link(FWW::Link &newLink, int ch, float CopelingX, float CopelingY){
  _Links[ch] = &newLink;
  CopelingsX[ch] = CopelingX;
  CopelingsY[ch] = CopelingY;
}
