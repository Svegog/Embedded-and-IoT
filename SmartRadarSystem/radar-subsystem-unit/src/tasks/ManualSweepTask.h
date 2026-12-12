#ifndef __MANUALSWEEP_TASK__
#define __MANUALSWEEP_TASK__

#include "kernel/Task.h"
#include "devices/servo/ServoMotor.h"
#include "devices/potentiometer/Pot.h"
#include <Arduino.h>

class ManualSweepTask: public Task {

    public:
        ManualSweepTask(ServoMotor* pMotor, Potentiometer* pPotentiometer);
        void tick();
    
    private:
        ServoMotor* pMotor;
        Potentiometer* pPotentiometer;

        int currentPos;
};

#endif