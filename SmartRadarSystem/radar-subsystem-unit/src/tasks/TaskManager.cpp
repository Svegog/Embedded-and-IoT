#include "TaskManager.h"
#include <Arduino.h>
#include "config.h"

TaskManager::TaskManager(
    SweepingTask* pSweepingTask, 
    Task* pBlinkingTask, 
    Task* pManualSweepTask, 
    HWPlatform* pHWPlatform, 
    Context* pContext
):
    pSweepingTask(pSweepingTask), 
    pBlinkingTask(pBlinkingTask), 
    pManualSweepTask(pManualSweepTask), 
    pHWPlatform(pHWPlatform), 
    pContext(pContext){

    sweepingSpeed = S1; // TOSEE, lasciamo qua o la mettiamo nel costruttore di SweepingTask?
    setState(Context::IDLE);

    pStartButton = pHWPlatform->getStartButton();
    pStopButton = pHWPlatform->getStopButton();
    pResetButton = pHWPlatform->getResetButton();

    pWorkingLed = pHWPlatform->getWorkingLed();
    pAlarmLed = pHWPlatform->getAlarmLed();
}

void TaskManager::tick(){
    switch (currentState)
    {
    case Context::IDLE:
        if (checkAndSetJustEntered()) {
            pHWPlatform->sleep();
            allTaskOff();
        }
        break;
    
    default:
        break;
    }
}

void TaskManager::setState(Context::SystemState state){
    currentState = state;
    stateTimestamp = millis();
    justEntered = true;
    pContext->setState(state);
}

long TaskManager::elapsedTimeInState(){
    return millis() - stateTimestamp;
}

bool TaskManager::checkAndSetJustEntered(){
    bool bak = justEntered;
    if (justEntered){
      justEntered = false;
    }
    return bak;
}

void TaskManager::allTaskOff() {
    pSweepingTask->setActive(false);
    pBlinkingTask->setActive(false);
    pManualSweepTask->setActive(false);
}