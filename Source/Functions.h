#ifndef Functions_H
#define Functions_H

namespace FWW{

  float mapf(float x, float in_min, float in_max, float out_min, float out_max);

  float Clamp(float value, float min, float max);
  float Step(float value, float target, float step);
  
  class Writable {
    public:
      virtual void Write(float Setting) = 0; 
  };
}

#endif
