#ifndef RadioRecever_H
#define RadioRecever_H

// include the RcReceverRadio libary
#include <AlfredoCRSF.h>

namespace Rc{

    class RadioRecever {
    private:
        int rxPin;
        int txPin;
        AlfredoCRSF crsf;
        bool ActiveConection = false;

    public:
        RadioRecever() : crsf() {}
    
        void setup(int rx, int tx);
        void update();
        bool isActive();
        int getChannel(int ch);
        float getChannelP(int ch);
        float getChannelNtP(int ch);
        bool getChannelActive(int ch);
    };
}

#endif
