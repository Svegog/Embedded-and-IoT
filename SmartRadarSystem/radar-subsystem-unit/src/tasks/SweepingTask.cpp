#include "SweepingTask.h"
#include <Arduino.h>
#include "config.h"

#define SETTLE_TIME 150

// MANCA LA TEMPERATURA E LA COMUNICAZIONE CON L'LCD

SweepingTask::SweepingTask(ServoMotor* pMotor, Sonar* pSonar, Context* pContext, TempSensor* pTempSensor):
    pMotor(pMotor), pSonar(pSonar), pContext(pContext), pTempSensor(pTempSensor), currentSpeed(S1) {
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
            pContext->setDistance(sector, d);
            Serial.print(F("S")); Serial.print(sector);
            Serial.print(F(" d=")); Serial.print(d);
            Serial.print(F(" T=")); Serial.println(temp);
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