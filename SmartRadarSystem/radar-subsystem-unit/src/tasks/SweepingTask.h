#ifndef __SWEEPING_TASK__
#define __SWEEPING_TASK__

#include "kernel/Task.h"
#include "devices/servo/ServoMotor.h"
#include "devices/sonar/Sonar.h"
#include "devices/temp/TempSensor.h"
#include "devices/lcd/Lcd.h"
#include "model/Context.h"
#include <Arduino.h>

class SweepingTask: public Task {

public:
  SweepingTask(ServoMotor* pMotor, Sonar* pSonar, Context* pContext, TempSensor* pTempSensor, Lcd* LCD);
  void tick();
  void setSpeed(float speed);
  void reset();

private:
  enum SweepingState { MOVING, MEASURE };

  void setState(SweepingState state);
  long elapsedTimeInState();

  bool checkAndSetJustEntered();
  long timeForSector();

  SweepingState state;
  long stateTimestamp;
  bool justEntered;

  ServoMotor* pMotor;
  Sonar* pSonar;
  Context* pContext;
  TempSensor* pTempSensor;
  Lcd* pLCD;

  int sector; // va da 0 a N_SECTOR - 1 in config
  int dir; // sostituisce la cosa del prof di SWEEPINGFWD e l'altra
  float currentSpeed;
};

#endif