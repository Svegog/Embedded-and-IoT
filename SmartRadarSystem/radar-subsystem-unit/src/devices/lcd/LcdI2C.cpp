#include "LcdI2C.h"
#include <Arduino.h>
#include "config.h"

LcdI2C::LcdI2C(int address): lcd(address, COLUMN, ROW){
    lcd.init();
    lcd.setCursor(0,0);
    lcd.print("Sector | Present");
    isActive = false;
}

void LcdI2C::on(){
    lcd.backlight();
    isActive = true;
}

bool LcdI2C::isOn(){
    return isActive;
}

void LcdI2C::printOnScreen(int sector, bool presence){
    lcd.setCursor(0,1);
    const char* toPrint = presence ? "Yes" : "No ";
    lcd.print("    " + (String)sector + " |   " + toPrint + "  ");
}

void LcdI2C::clearScreen(){
    lcd.clear();
}

void LcdI2C::off(){
    lcd.noBacklight();
    isActive = false;
}