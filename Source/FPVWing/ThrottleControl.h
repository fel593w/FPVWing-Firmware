#ifndef ThrottleControl_H
#define ThrottleControl_H

namespace Rc{

    class ThrottleControl {
    private:
        float TargetThrottle;
        float SmothendTrhottle;
        float Throttle;
        float throttleOverdriveOffcet;
        float ThrottleOverdriveTime;
        float ThrottleOverdriveStartThrottle;
        float ThrottleMaxStepSize;
      
    public:
      ThrottleControl(int TOT, float TOST, float TMSS);
      void SetTargetThrottle(float setting);
      float GetThrottle();
      void update();
    };
}

#endif
