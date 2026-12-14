#ifndef __LCD_I2C__
#define __LCD_I2C__

#include "Lcd.h"
#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

class LcdI2C: public Lcd {
    public:
        LcdI2C(int address);

        void on();
        void printOnScreen(int sector, bool presence);
        void off();

    private:
        LiquidCrystal_I2C lcd;
};

#endif