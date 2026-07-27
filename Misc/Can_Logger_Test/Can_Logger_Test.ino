#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_SDA 6
#define OLED_SCL 7
#define OLED_ADDR 0x3C

#define ADC_PIN 1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

enum Button {
  BTN_NONE,
  BTN_UP,
  BTN_RIGHT,
  BTN_OK,
  BTN_LEFT,
  BTN_BACK,
  BTN_DOWN
};

Button readButton() {
  int adc = analogRead(1);

  if (adc > 3450 && adc < 3700) return BTN_DOWN;        // 3590-3603
  if (adc > 2900 && adc < 3250) return BTN_BACK;        // 3090-3105
  if (adc > 2400 && adc < 2700) return BTN_LEFT;   // 2535-2550
  if (adc > 1750 && adc < 2050) return BTN_OK;     // 1890-1900
  if (adc > 1100 && adc < 1450) return BTN_RIGHT;  // 1280-1300
  if (adc > 450  && adc < 850)  return BTN_UP;     // 595-700

  return BTN_NONE;
}

void setup() {
  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    while (1);
  }

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
}

void loop() {

  Button button = readButton();

  const char *text;

  switch (button) {
    case BTN_UP:    text = "UP";    break;
    case BTN_DOWN:  text = "DOWN";  break;
    case BTN_LEFT:  text = "LEFT";  break;
    case BTN_RIGHT: text = "RIGHT"; break;
    case BTN_OK:    text = "OK";    break;
    case BTN_BACK:  text = "BACK";  break;
    default:        text = "NONE";  break;
  }

  display.clearDisplay();

  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);

  int16_t x1, y1;
  uint16_t w, h;
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);

  int x = (display.width() - w) / 2;
  int y = (display.height() - h) / 2;

  display.setCursor(x, y);
  display.print(text);

  display.display();

  delay(20);
}
