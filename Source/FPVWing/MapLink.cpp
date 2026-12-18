// my_class.cpp
#include "MapLink.h" // header in local directory
#include <iostream> // header in standard library

using namespace Rc;
using namespace std;

// include the Functions libary
#include "Functions.h"
#include "Link.h"

void MapLink::setup(float minValue, float maxValue){
  MaxValue = maxValue;
  MinValue = minValue;
}

void MapLink::Write(float Setting){
  for (int i = 0; i < MAX_LINK_AMOUNT; i++) {
    if (!_Links[i])
      continue;
    float outputValue = FWW::mapf((Setting * Copelings[i]), 
      MinValue, MaxValue, 
      _Links[i]->MinimumMap, _Links[i]->MaximumMap);
        
    _Links[i]->WriteFunction.Write(outputValue);
  }
}
void MapLink::Link(FWW::Link &newLink, int ch, float Copeling){
  _Links[ch] = &newLink;
  Copelings[ch] = Copeling;
}
