#ifndef MapLink_H
#define MapLink_H

#define MAX_LINK_AMOUNT 8 

#include "Functions.h"
#include "Link.h"

namespace Rc{  

  class MapLink {
    private:
      float MaxValue;
      float MinValue;
      float Copelings[MAX_LINK_AMOUNT];
      FWW::Link* _Links[MAX_LINK_AMOUNT];

    public: 
      void setup(float minValue, float maxValue);
      void Write(float Setting);
      void Link(FWW::Link &newLink, int ch, float Copeling);
  };

}

#endif
