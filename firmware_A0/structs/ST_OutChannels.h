#ifndef ST_OUTCHANNELS_H
#define ST_OUTCHANNELS_H

#include "../global/global.h"
#include "ST_RequestReceive.h"

typedef struct
{
  float min;
  float max;
} analog_range;

typedef struct
{
  int pwm_channel;
  int gpio_num;
  const char *tag;
  analog_range range;
  uint32_t voltage_duty;
  int16_t amperage_duty;
  int16_t current_duty;
  uint8_t enabled;
  uint8_t modeReceivedMaster;
} output_channel_t;

#endif