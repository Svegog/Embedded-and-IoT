#ifndef __TASKMANAGER_TASK__
#define __TASKMANAGER_TASK__

#include "kernel/Task.h"
#include "tasks/SweepingTask.h"
#include "tasks/BlinkingTask.h"
#include "tasks/ManualSweepTask.h"
#include "model/Context.h"
#include "model/HWPlatform.h"
#include <Arduino.h>

class TaskManager: public Task {

    public: 
        TaskManager(
            SweepingTask* pSweepingTask, 
            Task* pBlinkingTask, 
            Task* pManualSweepTask, 
            HWPlatform* pHWPlatform, 
            Context* pContext
        );
        void tick();
    
    private:
        SweepingTask* pSweepingTask; 
        Task* pBlinkingTask;
        Task* pManualSweepTask;
        HWPlatform* pHWPlatform;
        Context* pContext;

        Context::SystemState currentState;
          
        long elapsedTimeInState();
        bool checkAndSetJustEntered();
        void setState(Context::SystemState state);

        void allTaskOff();

        long stateTimestamp;
        bool justEntered;
        float sweepingSpeed;

        Button* pStartButton;
        Button* pStopButton;
        Button* pResetButton;

        Led* pWorkingLed;
        Led* pAlarmLed;
};

#endif