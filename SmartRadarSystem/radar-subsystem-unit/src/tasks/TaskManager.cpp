#include "TaskManager.h"
#include <Arduino.h>
#include "config.h"
#include "kernel/MsgService.h"

TaskManager::TaskManager(
    SweepingTask* pSweepingTask,
    BlinkingTask* pBlinkingTask,
    Task* pManualSweepTask,
    HWPlatform* pHWPlatform,
    Context* pContext
):
    pSweepingTask(pSweepingTask),
    pBlinkingTask(pBlinkingTask),
    pManualSweepTask(pManualSweepTask),
    pHWPlatform(pHWPlatform),
    pContext(pContext){

    pStartButton = pHWPlatform->getStartButton();
    pStopButton = pHWPlatform->getStopButton();
    pResetButton = pHWPlatform->getResetButton();

    pWorkingLed = pHWPlatform->getWorkingLed();
    pAlarmLed = pHWPlatform->getAlarmLed();
    pLCD = pHWPlatform->getLCD();

    setState(Context::IDLE);
}

void TaskManager::tick(){
    float currentDistance = pContext->getMinDistance();
    switch (currentState)
    {
    case Context::IDLE:
        if (checkAndSetJustEntered()) {
            Serial.println("Entering IDLE");
            allTaskOff();
            pHWPlatform->sleep();
        }

        if (pStartButton->isPressed()) {
            setState(Context::WORKING);
        }
        break;
    case Context::WORKING:
        if (checkAndSetJustEntered()) {
            Serial.println("Entering WORKING");
            pSweepingTask->setSpeed(S1);
            pSweepingTask->setActive(true);
            pWorkingLed->switchOn();
            pLCD->on();
        }

        if (pStopButton->isPressed()) {
            setState(Context::IDLE);
            break;
        }

        if (currentDistance <= D2 && currentDistance != NO_OBJ_DETECTED) {
            if (currentDistance < D1) {
                setState(Context::ALARM); // DA VALUTARE, facciamo passare sempre da PRE_ALARM?
                pSweepingTask->setActive(false);
            } else {
                setState(Context::PRE_ALARM);
            }
        }
        break;
    case Context::PRE_ALARM:
        if (checkAndSetJustEntered()) {
            Serial.println("Entering PREALARM");
            pSweepingTask->setSpeed(S2);
            pAlarmLed->switchOn();
        }

        if (pStopButton->isPressed()) {
            setState(Context::IDLE);
            break;
        }

        if (currentDistance > D2 || currentDistance == NO_OBJ_DETECTED) {
            setState(Context::WORKING);
        } else if (currentDistance < D1) {
            setState(Context::ALARM);
        }
        break;
    case Context::ALARM:
        if (checkAndSetJustEntered()) {
            Serial.println("Entering ALARM");
            pSweepingTask->setActive(false);
            pManualSweepTask->setActive(true);
            pBlinkingTask->setActive(true);
            pLCD->off();
        }

        if (pResetButton->isPressed()) {
            allTaskOff();
            setState(Context::WORKING);
        }
        break;
    default:
        Serial.println("ERRORE");
        break;
    }
}

void TaskManager::setState(Context::SystemState state){
    currentState = state;
    stateTimestamp = millis();
    justEntered = true;
    pContext->setState(state);
    MsgService.sendMsg(String("sw:st:") + Context::stateToString(state));
    pWorkingLed->switchOff();
    pAlarmLed->switchOff();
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
    pSweepingTask->reset();
    pBlinkingTask->setActive(false);
    pBlinkingTask->reset();
    pManualSweepTask->setActive(false);
    pContext->clearDistances();
}