#ifndef DUTY_H
#define DUTY_H

#include "../global/global.h"

void setAndUpdateduty(int16_t duty_value, int channel);
uint32_t getDuty(int channel);

#endif