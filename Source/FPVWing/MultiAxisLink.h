#ifndef MultiAxisLink_H
#define MultiAxisLink_H

#define MAX_LINK_AMOUNT 8 

#include "Functions.h"
#include "Link.h"

namespace Rc{

  class MultiAxisLink {
    private:
      float MaxValue;
      float MinValue;
      float CopelingsX[MAX_LINK_AMOUNT];
      float CopelingsY[MAX_LINK_AMOUNT];
      FWW::Link* _Links[MAX_LINK_AMOUNT];

    public: 
      void setup(float minValue, float maxValue);
      void Write(float SettingX, float SettingY);
      void Link(FWW::Link &newLink, int ch, float CopelingX, float CopelingY);
  };

}

#endif
