#ifndef Prop_H
#define Prop_H

// include the Servo library
#include <Servo.h>
#include "Functions.h"

namespace Rc{

    class Prop : public FWW::Writable {
    private:
      Servo servo;
      int maxSpeed;

    public: 
      void setup(int pin, int MaxSpeed);
      void Write(float Setting);
    };
}

#endif
