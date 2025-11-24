#ifndef INIT_H
#define INIT_H

#include "driver/ledc.h"
#include "hal/ledc_types.h"
#include "../global/global.h"

extern ledc_timer_config_t ledc_timer;
extern ledc_channel_config_t ledc_channel;

void pwm_init_all(void);

#endif