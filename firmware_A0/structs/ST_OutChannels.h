#ifndef ST_OUTCHANNELS_H
#define ST_OUTCHANNELS_H

#include "../global/global.h"


typedef struct
{
  int pwm_channel;
  int gpio_num;
  const char *name;
  int mode;
  int32_t voltage_duty;
  int32_t current_duty;
  float current_voltage;
  int enabled;
} output_channel_t;


#endif 