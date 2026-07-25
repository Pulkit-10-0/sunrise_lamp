#pragma once

#include <stdint.h>

#define PWM_RESOLUTION_BITS 11

#define PWM_MAX_DUTY ((1U << PWM_RESOLUTION_BITS) - 1)

void initializePWM();

void setWhiteBrightness(uint16_t duty);
void setYellowBrightness(uint16_t duty);