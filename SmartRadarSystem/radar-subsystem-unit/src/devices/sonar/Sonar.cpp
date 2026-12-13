#include "Sonar.h"
#include "Arduino.h"

Sonar::Sonar(int echoP, int trigP, float maxDistance) : echoPin(echoP), trigPin(trigP), maxDistance(maxDistance){
  temperature = 20; // default value
  timeOut = getTimeout();
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void Sonar::setTemperature(float temp){
  temperature = temp;
  timeOut = getTimeout();
}

float Sonar::getSoundSpeed(){
  return 331.5 + 0.6*temperature;
}

long Sonar::getTimeout() {
  return (long)(2.0 * maxDistance / getSoundSpeed() * 1000000.0) + 1000; // margine per la latenza dell'eco
}

float Sonar::getDistance(){
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10); // HC-SR04: trigger >= 10 us
    digitalWrite(trigPin, LOW);

    // pulseInLong usa micros(): non sottostima per colpa dell'ISR di ServoTimer2
    unsigned long tUS = pulseInLong(echoPin, HIGH, timeOut);
    if (tUS == 0) {
      return NO_OBJ_DETECTED;
    }
    float d = tUS / 1000000.0 / 2 * getSoundSpeed();
    return d > maxDistance ? NO_OBJ_DETECTED : d;
}

