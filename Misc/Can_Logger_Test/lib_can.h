#include "driver/twai.h"

#define CAN_TX 9
#define CAN_RX 8

void CANsetup() {
  twai_general_config_t g_config =
      TWAI_GENERAL_CONFIG_DEFAULT(
          (gpio_num_t)CAN_TX,
          (gpio_num_t)CAN_RX,
          TWAI_MODE_NORMAL
      );

  twai_timing_config_t t_config = TWAI_TIMING_CONFIG_125KBITS();

  // Accept all incoming CAN frames.
  twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();

  // Install TWAI driver - g = general, t = timing, f = filter
  esp_err_t result = twai_driver_install(&g_config, &t_config, &f_config);

  if (result != ESP_OK) {
    return;
  }

  // Start CAN/TWAI controller.
  result = twai_start();

  if (result != ESP_OK) {
    return;
  }
}

bool sendCANMessage(twai_message_t message) {
  // Wait up to 100 ms for space in the TX queue.
  esp_err_t result =
      twai_transmit(&message, pdMS_TO_TICKS(100));

  if (result == ESP_OK) {
    return true;
  }

  return false;
}