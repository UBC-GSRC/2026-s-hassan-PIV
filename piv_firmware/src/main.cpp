#include <Arduino.h>

#define LD_control_pin 28
#define HIGH_POWER_BUTTON_PIN 2
#define POWER_MODE_SWITCH_PIN 6
bool highPowerMode = false;

void changePowerMode();

void setup() {
  // put your setup code here, to run once:
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(LD_control_pin, OUTPUT);
  pinMode(HIGH_POWER_BUTTON_PIN, INPUT_PULLUP);
  pinMode(POWER_MODE_SWITCH_PIN, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(HIGH_POWER_BUTTON_PIN), changePowerMode, FALLING);
  analogWriteFreq(20000);
}

void loop() {
  if (highPowerMode) {
    analogWrite(LED_BUILTIN, 255); // 100%
    analogWrite(LD_control_pin, 255); // 100%
  } else {
    analogWrite(LD_control_pin, 255 / 20); // 5%
    // blink led to indicate low power mode
    analogWrite(LED_BUILTIN, 255 / 2); 
    delay(300);
    analogWrite(LED_BUILTIN, 0); 
  }
  delay(100);
}

void changePowerMode() {
  if (digitalRead(POWER_MODE_SWITCH_PIN) == LOW) {
    highPowerMode = true;
  } else {
    highPowerMode = false;
  }
}