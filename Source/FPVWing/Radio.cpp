// my_class.cpp
#include "Radio.h" // header in local directory
#include <Arduino.h> // header in standard library

using namespace Rc;
using namespace std;

// include the Functions libary
#include "Functions.h"

void RadioRecever::setup(int rx, int tx){
    // Set pins
    rxPin = rx;
    txPin = tx;
    
    // Starts up serial comunication to the radio
    Serial0.begin(420000, SERIAL_8N1, rxPin, txPin);
  
    if (!Serial0) {
      Serial.println("Faild to start comunication with the radio");
    }

    // Starting the interface with the radio
    crsf.begin(Serial0);
    Serial.println("Starting to search for singal from the radio");
}

void RadioRecever::update(){
    // Updates the conection with the radio
    crsf.update();

    // Check if the conection is active
    ActiveConection = crsf.isLinkUp();
}

bool RadioRecever::isActive(){
    return ActiveConection;
}

int RadioRecever::getChannel(int ch){
    if (!isActive())
        return 1000;
    return crsf.getChannel(ch);
}

float RadioRecever::getChannelP(int ch){
    if (!isActive())
        return 0;
    return FWW::mapf(getChannel(ch), 1000, 2000, 0, 1);
}

float RadioRecever::getChannelNtP(int ch){
    if (!isActive())
       return 0;
    return FWW::mapf(getChannel(ch), 1000, 2000, -1, 1);
}

bool RadioRecever::getChannelActive(int ch){
    if (!isActive())
       return false;
  return getChannel(ch) > 1500;  
}
