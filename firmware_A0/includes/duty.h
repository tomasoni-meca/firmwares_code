#ifndef DUTY_H
#define DUTY_H

#include "../global/global.h"

void setAndUpdateduty(uint32_t duty_value, int channel);
uint32_t getDuty(int channel);

#endif