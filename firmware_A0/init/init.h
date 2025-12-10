#ifndef INIT_H
#define INIT_H

#include "driver/ledc.h"
#include "hal/ledc_types.h"
//#include "driver/i2c_slave.h"
#include "driver/i2c.h"
//#include "driver/i2c_types.h"
//#include "hal/i2c_types.h"
#include "../global/global.h"
#include "../structs/ST_OutChannels.h"

extern ledc_timer_config_t ledc_timer;
extern ledc_channel_config_t ledc_channel;

void pwm_init_all(void);
void initializeConfigsToSlave(output_channel_t out_channel);
void init_i2c();

#endif