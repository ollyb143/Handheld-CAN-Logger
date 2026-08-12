#include "lib_kp.h"

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_SDA 6
#define OLED_SCL 7
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void dispsetup(){
  Wire.begin(OLED_SDA, OLED_SCL);

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    while (1);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.display();
}

/**************************************

      Number Select/CAN

**************************************/

unsigned long selLen(uint8_t currentLen){
  display.clearDisplay();
  display.display();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);

  char num = currentLen + '0';
  char text[2] = { num, '\0' };
  char cursor = '^';
  
  int16_t x1, y1;
  uint16_t w, h;

  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  int x = (display.width() - w) / 2;
  int y = (display.height() - h) / 2;

  while(1){
    display.clearDisplay();

    display.setCursor(x, y);
    display.println(num);

    display.setCursor(x, y+h);
    display.print(cursor);

    display.display();

    Button button = readButton(true, true);

    switch (button) {
      case BTN_UP:
        if (num == '8') {
            num = '1';
        }
        else {
            num++;
        }
        break;

      case BTN_DOWN:
        if (num == '1') {
            num = '8';
        }
        else {
            num--;
        }
        break;

      case BTN_OK:
        return num - '0';

      case BTN_BACK:
        return 0;
    }
  }
}

unsigned long selCANID(uint32_t currentid){
  display.clearDisplay();
  display.display();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);

  char id[4];
  char cursor[4] = "   ";
  uint8_t cursorPos = 0;

  sprintf(id, "%03X", currentid);

  int16_t x1, y1;
  uint16_t w, h;

  display.getTextBounds(id, 0, 0, &x1, &y1, &w, &h);

  int x = (display.width() - w) / 2;
  int y = (display.height() - h) / 2;

  while (1) {
    for (uint8_t i = 0; i < 3; i++){
      if(i == cursorPos){
        cursor[i] = '^';
      } else {
        cursor[i] = ' ';
      }
    }

    display.clearDisplay();

    display.setCursor(x, y);
    display.println(id);

    display.setCursor(x, y+h);
    display.print(cursor);

    display.display();

    Button button = readButton(true, true);

    switch (button) {
      case BTN_RIGHT:
        cursorPos = (++cursorPos) % 3;
        break;

      case BTN_LEFT:
        cursorPos = (cursorPos - 1 + 3) % 3;
        break;

      case BTN_UP:
        if (id[cursorPos] == '9') {
            id[cursorPos] = 'A';
        }
        else if (id[cursorPos] == 'F') {
            id[cursorPos] = '0';
        }
        else {
            id[cursorPos]++;
        }
        break;

      case BTN_DOWN:
        if (id[cursorPos] == 'A') {
            id[cursorPos] = '9';
        }
        else if (id[cursorPos] == '0') {
            id[cursorPos] = 'F';
        }
        else {
            id[cursorPos]--;
        }
        break;

      case BTN_OK: 
        {
          unsigned long value = strtoul(id, nullptr, 16);
          if (value <= 0x7FF) {   // Standard 11-bit CAN IDs are 0x000 to 0x7FF
            return value;
          }
        }
        break;
      case BTN_BACK:
        return 0;
    }
  }
}



/**************************************
      
      MENU

*************************************/

int displayMenu(const char* itemText[]) {
  int numItems = 0;

  while (itemText[numItems] != nullptr) {
    numItems++;
  }

  int cursorCurrent = 0;

  display.setTextSize(1);

  while (1) {
    display.clearDisplay();
    display.setCursor(0, 0);

    for (int i = 0; i < numItems; i++) {
      if (cursorCurrent == i) {
        display.fillRect(0, i * 8, 128, 8, SSD1306_WHITE);
        display.setTextColor(SSD1306_BLACK);
      } else {
        display.setTextColor(SSD1306_WHITE);
      }

      display.println(itemText[i]);
    }

    display.display();

    Button button = readButton(true, true);

    switch (button) {
      case BTN_DOWN:
        cursorCurrent = (cursorCurrent + 1) % numItems;
        break;

      case BTN_UP:
        cursorCurrent = (cursorCurrent - 1 + numItems) % numItems;
        break;

      case BTN_OK:
        return cursorCurrent;
      
      case BTN_BACK:
      case BTN_LEFT:
        return -1;

      default:
        break;
    }
  }
}