#include <Arduino.h>

#define ADC_PIN 1
#define debounceMS 400

unsigned long lastPress = 0;

void kpsetup(){
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
}

enum Button {
  BTN_NONE,
  BTN_UP,
  BTN_RIGHT,
  BTN_OK,
  BTN_LEFT,
  BTN_BACK,
  BTN_DOWN
};

Button readButton(bool wait, bool debounce) {
  if (debounce && millis() - lastPress < debounceMS) {
      return BTN_NONE;
  }

  Button button = BTN_NONE;
  
  do{
    int adc = analogRead(ADC_PIN);
    
    if (adc > 3450 && adc < 3700) button = BTN_DOWN;
    else if (adc > 2900 && adc < 3250) button = BTN_BACK;
    else if (adc > 2400 && adc < 2700) button = BTN_LEFT;
    else if (adc > 1750 && adc < 2050) button = BTN_OK;
    else if (adc > 1100 && adc < 1450) button = BTN_RIGHT;
    else if (adc > 450 && adc < 850) button = BTN_UP;

  } while (wait && button == BTN_NONE);

  if (button != BTN_NONE) {
    lastPress = millis();
  }

  return button;
}