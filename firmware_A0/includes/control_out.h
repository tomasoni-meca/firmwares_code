#ifndef CONTROL_OUT_H
#define CONTROL_OUT_H

#include "../global/global.h"
#include "../structs/ST_RequestReceive.h"

void pwmControlSignal(int16_t max, int16_t min, int channel);
channel_status veriftyModeAndIsEnable(uint8_t mode, uint8_t channel);
#endif