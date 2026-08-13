#pragma once

#include <stdint.h>

#include "src/ps5Controller/ps5Controller.h"

#define RCB3_MSG_SIZE 8

void rcb3_build_message(ps5Controller &ps5, uint8_t *rcb3_msg);
void rcb3_build_neutral_message(uint8_t *rcb3_msg);
