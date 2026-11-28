#ifndef MapLink_H
#define MapLink_H

#include "Functions.h"

namespace Rc{

  struct Link {
    FWW::Writable& WriteFunction;
    float MinimumMap;
    float MaximumMap;
  };
  
  class MapLink {
    private:
      float MaxValue;
      float MinValue;
      Rc::Link* _Links[4];

    public: 
      void setup(float minValue, float maxValue);
      void Write(float Setting);
      void Link(int ch, Rc::Link &newLink);
  };

}

#endif
