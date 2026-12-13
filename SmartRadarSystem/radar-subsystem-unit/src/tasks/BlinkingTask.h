#ifndef __BLINKING_TASK__
#define __BLINKING_TASK__

#include "kernel/Task.h"
#include "devices/leds/Led.h"
#include <Arduino.h>

class BlinkingTask: public Task {

public:
  BlinkingTask(Led* pLed); 
  void tick();
  void reset();

private:  
  enum BlinkingState { OFF, ON };
  void setState(BlinkingState state);
  long elapsedTimeInState();
  
  bool checkAndSetJustEntered();
  
  BlinkingState state;
  long stateTimestamp;
  bool justEntered;

  Led* pLed;
};

#endif