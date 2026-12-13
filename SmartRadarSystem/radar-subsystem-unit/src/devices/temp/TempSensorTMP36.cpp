#include "TempSensorTMP36.h"
#include "Arduino.h"
#include "kernel/Logger.h"

#define BANDGAP_VOLTAGE 1.1   // riferimento interno ATmega328P (+-10%, calibrabile col tester)
#define TEMP_MIN_VALID -20.0
#define TEMP_MAX_VALID 60.0
#define TEMP_DEFAULT 20.0

/*
 * Misura la Vcc reale leggendo il bandgap interno (1.1V) rispetto ad AVcc.
 * Serve perché da USB Vcc non è 5.00V e cala quando il servo si muove.
 */
static float readVcc(){
  ADMUX = _BV(REFS0) | _BV(MUX3) | _BV(MUX2) | _BV(MUX1);
  delay(2); // assestamento del riferimento
  ADCSRA |= _BV(ADSC);
  while (bit_is_set(ADCSRA, ADSC));
  uint16_t result = ADC;
  return BANDGAP_VOLTAGE * 1023.0 / result;
}

/*
 * TMP36: sensing interval [-40°C,  +125°C] mapped linearly in [0.1Vdc, 1.7Vdc]
 * so
 * - 0°C => tension: 500mV
 * - a change of 1 °C => change of 10mV
 * - precision: +- 2°C
 * formula °C = ((ADC value * 0.00488) - 0.5) / 0.01
 * where:
 * -  ADC value = analogue value read
 * - 0.00488 =  5Vdc/1024 = ADC precision
 * - 0.5 = Tension at zero degree
 * - 0.01 = stepVoltPerDegree
 *
 * IMPROVEMENTS to augment the precision
 * -  connecting AREF pin to 3.3Vdc - setting analogReference(EXTERNAL);
 * - instead of 0.00488 (i.e. 5Vdc/1024 = 0.00488) => 0.0032 (3.3Vdc/1024)/
 */
TempSensorTMP36::TempSensorTMP36(int p) : pin(p){
}

float TempSensorTMP36::getTemperature(){
  float values[5];
  float max = -1000;
  float min = 1000;

  float vcc = readVcc();
  analogRead(pin); // scartata: il mux deve assestarsi dopo il cambio di canale

  for (int i = 0; i < 5; i++){
    int value = analogRead(pin);
    float valueInCelsius = ((value * vcc / 1024.0) - 0.5) / 0.01;
    values[i] = valueInCelsius;
    if (valueInCelsius < min){
      min = valueInCelsius;
    }
    if (valueInCelsius > max){
      max = valueInCelsius;
    }
  }
  float sum = 0;
  int count = 0;
  for (int i = 0; i < 5; i++){
    if ((values[i] > min) && (values[i] < max)){
      sum = sum + values[i];
      count++;
    }
  }
  float temp = (count == 0) ? values[0] : sum / count;

  // sensore assente o guasto: valore non plausibile
  if (temp < TEMP_MIN_VALID || temp > TEMP_MAX_VALID){
    return TEMP_DEFAULT;
  }
  return temp;
}
