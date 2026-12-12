#ifndef __SWEEPING_TASK__
#define __SWEEPING_TASK__

#include "kernel/Task.h"
#include "devices/servo/ServoMotor.h"
#include "devices/sonar/Sonar.h"
#include "model/Context.h"
#include <Arduino.h>

class SweepingTask: public Task {

public:
  SweepingTask(ServoMotor* pMotor, Sonar* pSonar, Context* pContext, float speed); 
  void tick();
  void setSpeed(float speed);

private:  
  void setState(int state);
  long elapsedTimeInState();
  
  bool checkAndSetJustEntered();
  
  enum { SWEEPING_FWD, SWEEPING_BWD } state;
  long stateTimestamp;
  bool justEntered;

  ServoMotor* pMotor;
  Sonar* pSonar;
  Context* pContext;

  float currentSpeed;
  int currentPos;
};

#endif