#include <Arduino.h>
#include <avr/sleep.h>
#include <EnableInterrupt.h>
#include "HWPlatform.h"

#include "kernel/MsgService.h"
#include "kernel/Logger.h"
#include "config.h"
#include "devices/leds/Led.h"
#include "devices/buttons/ButtonImpl.h"
#include "devices/servo/ServoMotorImpl.h"
#include "devices/sonar/Sonar.h"
#include "devices/temp/TempSensorTMP36.h"
#include "devices/potentiometer/Pot.h"
#include "devices/lcd/LcdI2C.h"

void wakeUp(){
}

void HWPlatform::sleep(){
  pWorkingLed->switchOff();
  pAlarmLed->switchOff();
  pServo->off();
  pLCD->off();
  Serial.flush(); // svuota la seriale prima di dormire

  enableInterrupt(START_PIN | PINCHANGEINTERRUPT, wakeUp, RISING);
  set_sleep_mode(SLEEP_MODE_PWR_DOWN);
  sleep_enable();
  sleep_mode(); // l'esecuzione si ferma qui fino a START
  sleep_disable();
  disableInterrupt(START_PIN);
  pServo->on();
}

HWPlatform::HWPlatform(){
  pStartButton = new ButtonImpl(START_PIN);
  pStopButton = new ButtonImpl(STOP_PIN);
  pResetButton = new ButtonImpl(RESET_PIN);

  pWorkingLed = new Led(WORKING_LED_PIN);
  pAlarmLed = new Led(ALARM_LED_PIN);

  pPotentiometer = new Potentiometer(POT_PIN);
  pServo = new ServoMotorImpl(SERVO_PIN);
  pSonar = new Sonar(ECHO_PIN, TRIG_PIN, SONAR_MAX_DIST);
  pTempSensor = new TempSensorTMP36(TEMP_PIN);
  pLCD = new LcdI2C(I2C_LCD_ADDRESS);
}

void HWPlatform::init(){
  pSonar->setTemperature(pTempSensor->getTemperature());
  pServo->on();
}

Button* HWPlatform::getStartButton(){
  return this->pStartButton;
}

Button* HWPlatform::getStopButton(){
  return this->pStopButton;
}

Button* HWPlatform::getResetButton(){
  return this->pResetButton;
}

Led*  HWPlatform::getWorkingLed(){
  return this->pWorkingLed;
}

Led*  HWPlatform::getAlarmLed(){
  return this->pAlarmLed;
}

ServoMotor* HWPlatform::getMotor(){
  return this->pServo;
}

Sonar* HWPlatform::getSonar(){
  return this->pSonar;
}

TempSensor* HWPlatform::getTempSensor(){
  return this->pTempSensor;
}

Potentiometer* HWPlatform::getPotentiometer() {
  return this->pPotentiometer;
}

Lcd* HWPlatform::getLCD() {
  return this->pLCD;
}

void HWPlatform::test(){
  /* pulsanti: 1 = premuto
  Logger.log("BTN start:" + String(pStartButton->isPressed())
           + " stop:"  + String(pStopButton->isPressed())
           + " reset:" + String(pResetButton->isPressed()));

  pWorkingLed->switchOn();
  pAlarmLed->switchOn();
  delay(300);
  pWorkingLed->switchOff();
  pAlarmLed->switchOff();

  pPotentiometer->sync();
  float pot = pPotentiometer->getValue();
  Logger.log("POT: " + String(pot));

  float temp = pTempSensor->getTemperature();
  pSonar->setTemperature(temp);
  Logger.log("TEMP: " + String(temp));

  float d = pSonar->getDistance();
  Logger.log("SONAR: " + String(d) + (pSonar->isDetected() ? " (obj)" : " (none)"));

  pServo->on();
  pServo->setPosition((int)(pot * 180));
  delay(300);
  pServo->off(); */

  pServo->on();

  Logger.log(F("SERVO: 0 -> 180"));
  for (int angle = 0; angle <= 180; angle++){
    pServo->setPosition(angle);
    delay(10);
  }

  Logger.log(F("SERVO: 180 -> 0"));
  for (int angle = 180; angle >= 0; angle--){
    pServo->setPosition(angle);
    delay(10);
  }

  pServo->off();
}

