#ifndef __SONAR__
#define __SONAR__

#include "PresenceSensor.h"
#include "ProximitySensor.h"

#define NO_OBJ_DETECTED -1

class Sonar: public ProximitySensor/*, public PresenceSensor*/ {

public:  
  Sonar(int echoPin, int trigPin, float maxDistance);
  float getDistance();
  void setTemperature(float temp);

private:
    float getSoundSpeed();
    long getTimeout();
    
    float temperature;    
    int echoPin, trigPin;
    long timeOut;
    float maxDistance;
};

#endif 
