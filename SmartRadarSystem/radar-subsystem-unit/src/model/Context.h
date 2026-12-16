#ifndef __CONTEXT__
#define __CONTEXT__

#include "config.h"

class Context {

public:
  enum SystemState { IDLE, WORKING, PRE_ALARM, ALARM };

  Context();

  void setState(SystemState s);
  SystemState getState();

  void setCurrentSector(int sector);
  int getCurrentSector();

  void setDistance(int sector, float distance);
  float getDistance(int sector);
  void clearDistances();

  float getMinDistance();

  static const char* stateToString(SystemState state);

private:
  SystemState state;
  int currentSector;
  float distances[N_SECTORS];
};

#endif