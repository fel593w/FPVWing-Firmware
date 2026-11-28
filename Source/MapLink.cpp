// my_class.cpp
#include "MapLink.h" // header in local directory
#include <iostream> // header in standard library

using namespace Rc;
using namespace std;

// include the Functions libary
#include "Functions.h"

void MapLink::setup(float minValue, float maxValue){
  MaxValue = maxValue;
  MinValue = minValue;
}

void MapLink::Write(float Setting){
  for (int i = 0; i < 4; i++) {
    if (!_Links[i])
      continue;
    float outputValue = FWW::mapf(Setting, MinValue, MaxValue, 
    _Links[i]->MinimumMap, _Links[i]->MaximumMap);
        
    _Links[i]->WriteFunction.Write(outputValue);
  }
}

void MapLink::Link(int ch, Rc::Link &newLink){
  _Links[ch] = &newLink;
}
