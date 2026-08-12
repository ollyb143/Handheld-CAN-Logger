#include "lib_can.h"
#include "lib_display.h"

const char* mainMenu[] = {
  "CAN Send",
  "CAN Receive",
  "Settings",
  nullptr
};

const char* canTxMenu[] = {
  "CAN ID",
  "Data Length",
  "CAN Data",
  "Hz",
  "Send",
  nullptr
};

void canSend(){
  uint8_t hz = 1;
  twai_message_t message = {
    .identifier = 0x001,
    .data_length_code = 8
  };

  while(1){
    int selected = displayMenu(canTxMenu);

    switch (selected){
      case -1:
        return;
    
      case 0:
        {
          unsigned long canid = selCANID(message.identifier);
          message.identifier = canid;
        }
        break;
      
      case 1:
        message.data_length_code = selLen(message.data_length_code);
        break;
    }
  }
}

void setup() {
  dispsetup();
  kpsetup();
}

void loop() {
  int selected = displayMenu(mainMenu);

  switch (selected){
    case 0:
      canSend();
      break;
  }
}