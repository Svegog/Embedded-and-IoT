#include <Arduino.h>
#include "config.h"
#include "kernel/Scheduler.h"
#include "kernel/Logger.h"
#include "kernel/MsgService.h"
#include "model/HWPlatform.h"
#include "tasks/TestHWTask.h"
#include "tasks/SweepingTask.h"
#include "tasks/BlinkingTask.h"
#include "tasks/ManualSweepTask.h"

// #define __TESTING_HW__

Scheduler sched;

HWPlatform* pHWPlatform;
Context* pContext;

void setup() {
  MsgService.init();
  sched.init(50);

  pHWPlatform = new HWPlatform();
  pHWPlatform->init();
  pContext = new Context();

  SweepingTask* pSweepingTask = new SweepingTask(
    pHWPlatform->getMotor(),
    pHWPlatform->getSonar(),
    pContext
  );
  pSweepingTask->init(SWEEPING_PERIOD);

  BlinkingTask* pBlinkingTask = new BlinkingTask(
    pHWPlatform->getAlarmLed();
  );
  pBlinkingTask->init(BLINKING_PERIOD);

  Task* pManualSweepTask = new ManualSweepTask(
    pHWPlatform->getMotor();
    pHWPlatform->getPotentiometer();
  );
  pManualSweepTask->init(MANUAL_SWEEP_PERIOD);

  Task* pTaskManager = new TaskManager(
    pHWPlatform,
    pContext,
    pSweepingTask,
    pBlinkingTask,
    pManualSweepTask
  );
  pTaskManager->init(MANAGER_PERIOD);

  sched.addTask(pTaskManager);
  sched.addTask(pSweepingTask);
  sched.addTask(pBlinkingTask);
  sched.addTask(pManualSweepTask);

#ifdef __TESTING_HW__
 /* Testing */
 Task* pTestHWTask = new TestHWTask(pHWPlatform);
 pTestHWTask->init(500);
 sched.addTask(pTestHWTask);
#endif
}

void loop() {
    sched.schedule();
}