#ifndef CONTROL_OUT_H
#define CONTROL_OUT_H

#include "../global/global.h"
#include "../structs/ST_RequestReceive.h"

void pwmControlSignal(uint32_t dutyTarget, uint32_t dutyAtual, int channel);
channel_status setMode(uint8_t mode, uint8_t channel);
void setDuty(float value, uint8_t channel);
#endif