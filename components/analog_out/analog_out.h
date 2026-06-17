#ifndef ANALOG_OUT_H
#define ANALOG_OUT_H

#include "init/init.h"
#include "firmware_74hc595/firmware_74hc595.h"

esp_err_t analog_outputs_init(void);
esp_err_t analog_output_set_enable(int channel, bool enable);
esp_err_t analog_output_set_value(int channel, uint32_t duty);

#endif
