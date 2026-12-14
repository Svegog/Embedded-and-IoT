#ifndef __CONFIG__
#define __CONFIG__

#define START_PIN 2
#define STOP_PIN 3
#define RESET_PIN 4

#define WORKING_LED_PIN 5
#define ALARM_LED_PIN 6

#define POT_PIN A0
#define TEMP_PIN A1
#define SERVO_PIN 9

#define TRIG_PIN 7
#define ECHO_PIN 8

#define COLUMN 16
#define ROW 2
#define I2C_LCD_ADDRESS 0x27
#define I2C_LCD_SDA A4
#define I2C_LCD_SCL A5

#define N_SECTORS 6
#define BASEDEGREE (180/N_SECTORS)
#define S1 2.0 // settori al secondo, vincoli: 1000 / speed > SETTLE_TIME; multiplo di periodo di Sweeping
#define S2 4.0
#define D1 0.20
#define D2 0.50

#define SONAR_MAX_DIST (D2 + 0.10)

// TEMPORANEI
#define SWEEPING_PERIOD 50
#define MANAGER_PERIOD 50
#define BLINKING_PERIOD 100
#define MANUAL_SWEEP_PERIOD 50


#endif
