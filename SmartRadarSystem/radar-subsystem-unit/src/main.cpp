#include <Arduino.h>
#include "config.h"
#include "kernel/Scheduler.h"
#include "kernel/Logger.h"
#include "kernel/MsgService.h"
#include "model/HWPlatform.h"
#include "tasks/TestHWTask.h"
#include "tasks/SweepingTask.h"
#include "tasks/BlinkingTask.h"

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

  Task* pSweepingTask = new SweepingTask(
    pHWPlatform->getMotor(),
    pHWPlatform->getSonar(), // da finire i dispositivi
    pContext
  );
  pSweepingTask->init(SWEEPING_PERIOD);
  pSweepingTask->setActive(false);

  Task* pTaskManager = new TaskManager(
    pHWPlatform,
    pContext,
    pSweepingTask // DA METTERE L'ALTRO TASK
  );
  pTaskManager->init(MANAGER_PERIOD);

  sched.addTask(pTaskManager);
  sched.addTask(pSweepingTask);
  // ULTIMO TASK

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