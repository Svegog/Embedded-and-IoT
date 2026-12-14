#include "LcdI2C.h"
#include <Arduino.h>
#include "config.h"

LcdI2C::LcdI2C(int address): lcd(address, COLUMN, ROW){
    lcd.init();
    lcd.setCursor(0,0);
    lcd.print("Sector | Present");
}

void LcdI2C::on(){
    lcd.backlight();
}

void LcdI2C::printOnScreen(int sector, bool presence){
    char line[COLUMN + 1];
    snprintf(line, sizeof(line), "%6d | %5s  ", sector + 1, presence ? "Yes" : "No ");
    lcd.setCursor(0, 1);
    lcd.print(line);
}

void LcdI2C::off(){
    lcd.noBacklight();
}