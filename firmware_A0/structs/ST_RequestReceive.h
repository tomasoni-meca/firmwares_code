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
    REQUEST,
    RECEIVE,
} i2c_type_event;

#endif