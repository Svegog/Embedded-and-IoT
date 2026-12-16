#include "Context.h"
#include "devices/sonar/Sonar.h"
#include "kernel/Logger.h"

Context::Context(){
  state = IDLE;
  currentSector = 0;
  clearDistances();
}

void Context::setState(SystemState s){
  state = s;
  Logger.log("STATE: " + String(s));
}

Context::SystemState Context::getState(){
  return state;
}

void Context::setCurrentSector(int sector){
  if (sector >= 0 && sector < N_SECTORS){
    currentSector = sector;
  }
}

int Context::getCurrentSector(){
  return currentSector;
}

void Context::setDistance(int sector, float distance){
  if (sector >= 0 && sector < N_SECTORS){
    distances[sector] = distance;
  }
}

float Context::getDistance(int sector){
  if (sector >= 0 && sector < N_SECTORS){
    return distances[sector];
  }
  return NO_OBJ_DETECTED;
}

void Context::clearDistances(){
  for (int i = 0; i < N_SECTORS; i++){
    distances[i] = NO_OBJ_DETECTED;
  }
}

float Context::getMinDistance(){
  float min = SONAR_MAX_DIST;
  for (int i = 0; i < N_SECTORS; i++){
    if (distances[i] == NO_OBJ_DETECTED) {
      continue;
    } else if (distances[i] < min) {
      min = distances[i];
    }
  }
  return min > D2 ? NO_OBJ_DETECTED : min;
}

const char* Context::stateToString(SystemState state) {
    switch (state) {
    case IDLE:
        return "IDLE";
    case WORKING:
        return "WORKING";
    case PRE_ALARM:
        return "PRE_ALARM";
    case ALARM:
        return "ALARM";
    default:
		return "UNKNOWN";
    }
}