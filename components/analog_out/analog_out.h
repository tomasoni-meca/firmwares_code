#ifndef ANALOG_OUT_H
#define ANALOG_OUT_H

#include "init/init.h"

esp_err_t analog_outputs_init(void);
esp_err_t analog_output_set_mode(int channel, analog_output_type_t type, uint8_t range);
esp_err_t analog_output_set_raw_offset(int channel, analog_output_type_t type, uint8_t range, int32_t offset);
esp_err_t analog_output_set_enable(int channel, bool enable);
esp_err_t analog_output_set_value(int channel, uint32_t duty);

#endif
