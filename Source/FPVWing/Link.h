#ifndef Link_H
#define Link_H

#include "Functions.h"

namespace FWW {

  struct Link {
    FWW::Writable& WriteFunction;
    float MinimumMap;
    float MaximumMap;
  };
}

#endif
