#include "tasks/BlinkingTask.h"
#include <Arduino.h>
#include "config.h"

BlinkingTask::BlinkingTask(Led* pLed): 
    pLed(pLed) {
    setState(OFF);
}
  
void BlinkingTask::tick(){
    switch (state){   
    case OFF: {
        if (this->checkAndSetJustEntered()){
            pLed->switchOff();
        }
        setState(ON);
        break;
    }
    case ON: {
        if (this->checkAndSetJustEntered()){
            pLed->switchOn();
        }
        setState(OFF);
        break;
    }
    }
}


void BlinkingTask::setState(BlinkingState s){
    state = s;
    stateTimestamp = millis();
    justEntered = true;
}

long BlinkingTask::elapsedTimeInState(){
    return millis() - stateTimestamp;
}

bool BlinkingTask::checkAndSetJustEntered(){
    bool bak = justEntered;
    if (justEntered){
      justEntered = false;
    }
    return bak;
}

void BlinkingTask::reset(){
    setState(OFF);
}
