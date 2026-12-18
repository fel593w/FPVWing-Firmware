#ifndef PIDControler_H
#define PIDControler_H

// include the Servo library
#include <ESP32Servo.h>
#include <PID_v1.h>
#include "Functions.h"

namespace Rc{

    class PIDControler : public FWW::Writable {
    private:
      float Setpoint;

    public: 
      float P;
      float I;
      float D;
      float Output;
      float* Input;
      void Write(float Setting);
    };
}

#endif
