#include "SweepingTask.h"
#include <Arduino.h>
#include "config.h"
#include "kernel/MsgService.h"

#define SETTLE_TIME 150

SweepingTask::SweepingTask(ServoMotor* pMotor, Sonar* pSonar, Context* pContext, TempSensor* pTempSensor, Lcd* pLCD):
    pMotor(pMotor), pSonar(pSonar), pContext(pContext), pTempSensor(pTempSensor), pLCD(pLCD), currentSpeed(S1) {
    this->sector = 0;
    this->dir = 1;
    setState(MOVING);
}

void SweepingTask::tick(){
    switch (state){
    case MOVING: {
            if (checkAndSetJustEntered()) {
                pMotor->setPosition(sector * BASEDEGREE + BASEDEGREE / 2);
                pContext->setCurrentSector(sector);
            }

            if (elapsedTimeInState() >= SETTLE_TIME) {
                setState(MEASURE);
            }
        break;
    }
    case MEASURE: {
        if (checkAndSetJustEntered()){
            float temp = pTempSensor->getTemperature();
            pSonar->setTemperature(temp);
            float d = pSonar->getDistance();
            
            MsgService.sendMsg(String("sw:se:") + this->sector + ":" + d);

            pContext->setDistance(sector, d);
            pLCD->printOnScreen(sector, d != NO_OBJ_DETECTED);

            // Serial.print(F("S")); Serial.print(sector + 1);
            // Serial.print(F(" d=")); Serial.print(d);
            // Serial.print(F(" T=")); Serial.println(temp);
        }
        if (elapsedTimeInState() >= timeForSector() - SETTLE_TIME){
            if (sector + dir < 0 || sector + dir >= N_SECTORS){
                dir = -dir;
            }
            sector += dir;
            setState(MOVING);
        }
        break;
    }
    }
}

void SweepingTask::setSpeed(float speed) {
    this->currentSpeed = speed;
}

void SweepingTask::setState(SweepingState s){
    this->state = s;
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

long SweepingTask::timeForSector(){
    return (long)(1000.0/this->currentSpeed);
}

void SweepingTask::reset(){
    sector = 0;
    dir = 1;
    setState(MOVING);
}