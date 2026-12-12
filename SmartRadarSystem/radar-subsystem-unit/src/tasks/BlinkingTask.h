#ifndef __BLINKING_TASK__
#define __BLINKING_TASK__

#include "kernel/Task.h"
#include "devices/leds/Led.h"
#include <Arduino.h>

class BlinkingTask: public Task {

public:
  BlinkingTask(Led* pLed); 
  void tick();

private:  
  void setState(int state);
  long elapsedTimeInState();
  
  bool checkAndSetJustEntered();
  void reset();
  
  enum { OFF, ON } state;
  long stateTimestamp;
  bool justEntered;

  Led* pLed;
};

#endif