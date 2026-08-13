#include <esp32-hal-bt-mem.h>

#include "src/ps5Controller/ps5Controller.h"

#include "config.h"
#include "rcb3.h"

void setup() {
  Serial.begin(115200);
  Serial1.begin(BAUD_RATE, SERIAL_8N1, UART_RX_PIN, UART_TX_PIN);
  ps5.begin(CONTROLLER_MAC);
}

void loop() {
  uint8_t rcb3_msg[RCB3_MSG_SIZE];
  static uint8_t led_value = 0;

  if (ps5.isConnected()) {
    rcb3_build_message(ps5, rcb3_msg);
    led_value = led_value == 0 ? 0x80 : 0;
  } else {
    rcb3_build_neutral_message(rcb3_msg);
    led_value = 0;
  }

  Serial1.write(rcb3_msg, sizeof(rcb3_msg));
  rgbLedWrite(WS2812_PIN, led_value, 0, 0);

  delay(UART_MINIMUM_INTERVAL);
}
