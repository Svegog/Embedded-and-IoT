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
  void setState(BlinkingState state);
  long elapsedTimeInState();
  
  bool checkAndSetJustEntered();
  
  enum BlinkingState { OFF, ON };
  BlinkingState state;
  long stateTimestamp;
  bool justEntered;

  Led* pLed;
};

#endif