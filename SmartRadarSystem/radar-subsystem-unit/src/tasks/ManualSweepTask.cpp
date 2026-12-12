#include "ManualSweepTask.h"
#include <Arduino.h>
#include "config.h"
#include "kernel/Logger.h"

ManualSweepTask::ManualSweepTask(ServoMotor* pMotor, Potentiometer* pPotentiometer):
    pMotor(pMotor), pPotentiometer(pPotentiometer) {
    }

void ManualSweepTask::tick() {
    pPotentiometer->sync();
    currentPos = pPotentiometer->getValue() * 180;
    pMotor->setPosition(currentPos);
}