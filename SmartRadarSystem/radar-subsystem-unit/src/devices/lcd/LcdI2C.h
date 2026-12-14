#ifndef __LCD_I2C__
#define __LCD_I2C__

#include "Lcd.h"
#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

class LcdI2C: public Lcd {
    public:
        LcdI2C(int address);

        void on();
        bool isOn();
        void printOnScreen(int sector, bool presence);
        void clearScreen();
        void off();

    private:
        bool isActive;
        LiquidCrystal_I2C lcd;
};

#endif