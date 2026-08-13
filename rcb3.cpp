#include "rcb3.h"

#include <Arduino.h>

#include "config.h"

#define PS5_AXIS_MIN -128
#define PS5_AXIS_MAX 127

enum rcb3_dpad_t {
  RCB3_DPAD_UP = 1,
  RCB3_DPAD_DOWN = 2,
  RCB3_DPAD_RIGHT = 4,
  RCB3_DPAD_LEFT = 8,
};

static inline uint8_t convert_axis(int value) {
  value = map(value, PS5_AXIS_MIN, PS5_AXIS_MAX, STICK_MINIMUM_VALUE,
              STICK_MAXIMUM_VALUE);
  value = constrain(value, STICK_MINIMUM_VALUE, STICK_MAXIMUM_VALUE);
  value = abs(value - STICK_NEUTRAL_VALUE) < STICK_DEADZONE
              ? STICK_NEUTRAL_VALUE
              : value;
  return (uint8_t)value;
}

static inline uint8_t convert_dpad(ps5Controller &ps5) {
  uint8_t dpad = 0;
  if (ps5.Up() || ps5.UpRight() || ps5.UpLeft()) dpad |= RCB3_DPAD_UP;
  if (ps5.Down() || ps5.DownRight() || ps5.DownLeft()) dpad |= RCB3_DPAD_DOWN;
  if (ps5.Right() || ps5.UpRight() || ps5.DownRight()) dpad |= RCB3_DPAD_RIGHT;
  if (ps5.Left() || ps5.UpLeft() || ps5.DownLeft()) dpad |= RCB3_DPAD_LEFT;
  return dpad;
}

static inline uint8_t calc_checksum(const uint8_t *rcb3_msg) {
  uint8_t checksum = 0;
  for (uint8_t i = 1; i < 7; ++i) {
    checksum += rcb3_msg[i];
  }
  return checksum & 0x7F;
}

void rcb3_build_message(ps5Controller &ps5, uint8_t *rcb3_msg) {
  rcb3_msg[0] = 0x80;

  rcb3_msg[1] = (ps5.Square() << 0) | (ps5.L1() << 1) | (ps5.L2() << 2) |
                (ps5.R1() << 3) | (ps5.R2() << 4);
  rcb3_msg[2] = convert_dpad(ps5) | (ps5.Triangle() << 4) |
                (ps5.Cross() << 5) | (ps5.Circle() << 6);
  if (ps5.Options()) {
    rcb3_msg[2] |= 0x03;
  }
  if (ps5.Share()) {
    rcb3_msg[2] |= 0x0c;
  }

  rcb3_msg[3] = convert_axis(ps5.LStickX());
  rcb3_msg[4] = convert_axis(ps5.LStickY());
  rcb3_msg[5] = convert_axis(ps5.RStickX());
  rcb3_msg[6] = convert_axis(ps5.RStickY());

  rcb3_msg[7] = calc_checksum(rcb3_msg);
}

void rcb3_build_neutral_message(uint8_t *rcb3_msg) {
  rcb3_msg[0] = 0x80;
  rcb3_msg[1] = 0;
  rcb3_msg[2] = 0;
  rcb3_msg[3] = STICK_NEUTRAL_VALUE;
  rcb3_msg[4] = STICK_NEUTRAL_VALUE;
  rcb3_msg[5] = STICK_NEUTRAL_VALUE;
  rcb3_msg[6] = STICK_NEUTRAL_VALUE;
  rcb3_msg[7] = calc_checksum(rcb3_msg);
}
