#include "global.h"

//output_channel_t outputs[NUM_OUTPUTS] = {0};
i2c_context_slave *i2c_ctx = NULL;
slave_mode_execution_t action_slave = NON_INITIALIZED;

analog_range MAX_0_20mA = {0.0f, 20.0f};
analog_range MAX_4_20mA = {4.0f, 20.0f};
analog_range MAX_0_10V = {0.0f, 10.0f};
analog_range MAX_2_10V = {2.0f, 10.0f};
analog_range MAX_MINUS_10_10V = {-10.0f, 10.0f};