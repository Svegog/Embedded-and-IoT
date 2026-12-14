#ifndef __LCD__
#define __LCD__

#include <Arduino.h>

class Lcd {

public:
    virtual void on() = 0;
    virtual bool isOn() = 0;
    virtual void printOnScreen(int sector, bool presence) = 0;
    virtual void clearScreen() = 0;
    virtual void off() = 0;
};

#endif