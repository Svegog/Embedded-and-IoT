#include "SweepingTask.h"
#include <Arduino.h>
#include "config.h"
#include "kernel/Logger.h"

#define FWD_TIME 2000
#define BWD_TIME 1000
#define START_TIME 100
#define RESET_TIME 500


SweepingTask::SweepingTask(ServoMotor* pMotor, Sonar* pSonar, Context* pContext, float speed): 
    pMotor(pMotor), pSonar(pSonar), pContext(pContext){
    setState(SWEEPING_FWD);
    this->currentSpeed = speed;
}
  
void SweepingTask::tick(){
    switch (state){
    case SWEEPING_FWD: {        
        if (this->checkAndSetJustEntered()){
            Logger.log(F("[SWT] SWEEPING_FWD"));
        }
        
        /* update motor pos*/

        long dt = elapsedTimeInState();
        currentPos = (((float) dt)/FWD_TIME)*180;
        pMotor->setPosition(currentPos);

        if (dt > FWD_TIME){
            setState(SWEEPING_BWD);
        }
        break;       
    }
    case SWEEPING_BWD: {        
        if (this->checkAndSetJustEntered()){
            Logger.log(F("[SWT] SWEEPING_BWD"));
        }

        /* update motor pos*/
        
        long dt = elapsedTimeInState();
        currentPos = (((float) dt)/BWD_TIME)*180;
        pMotor->setPosition(currentPos);
        
        if (dt > BWD_TIME){
            setState(SWEEPING_FWD);
        }
        break;       
    }
    }
}

void SweepingTask::setSpeed(float speed) {
    this->currentSpeed = speed;
}

void SweepingTask::setState(int s){
    state = s;
    stateTimestamp = millis();
    justEntered = true;
}

long SweepingTask::elapsedTimeInState(){
    return millis() - stateTimestamp;
}

bool SweepingTask::checkAndSetJustEntered(){
    bool bak = justEntered;
    if (justEntered){
      justEntered = false;
    }
    return bak;
}
