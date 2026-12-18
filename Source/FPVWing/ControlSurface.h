#ifndef ControlSurface_H
#define ControlSurface_H

// include the Servo library
#include <ESP32Servo.h>
#include "Functions.h"

namespace Rc{

    class ControlSurface : public FWW::Writable {
    private:
      Servo servo;
      int maxRange;
      int minRange;
      bool reverse;

    public: 
      void Setup(int pin, int MinRange, int MaxRange, bool Reverse);
      void WriteRaw(int angle);
      void Write(float Setting);
    };
}

#endif
