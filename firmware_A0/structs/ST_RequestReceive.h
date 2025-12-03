#ifndef ST_REQUESTRECEIVE_H
#define ST_REQUESTRECEIVE_H

#include "../global/global.h"

typedef struct
{
    uint8_t analog_data_buffer[sizeof(int)];
    uint8_t analog_received_buffer[sizeof(int)];
    uint8_t request_cmd_data[1]; 
    uint8_t command_data[1];
} i2c_context_slave;

typedef enum
{
    NON_INITIALIZED,
    MODE_0_20mA,
    MODE_4_20mA,
    MODE_0_10V,
    MODE_2_10V,
    MODE_MINUS_10_10V,
} slave_mode_execution_t;

#endif