// my_class.cpp
#include "Functions.h" // header in local directory
#include <iostream> // header in standard library

using namespace FWW;
using namespace std;

float FWW::mapf(float x, float in_min, float in_max, float out_min, float out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

float FWW::Clamp(float value, float min, float max)
{
  if (value < min)
    return min;
  if (value > max)
    return max;
  return value;
}

float FWW::Step(float value, float target, float step)
{
  return Clamp(target, value - step, value + step);
}