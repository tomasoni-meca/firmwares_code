#ifndef ST_REQUESTRECEIVE_H
#define ST_REQUESTRECEIVE_H

#include "../global/global.h"

typedef struct
{
    QueueHandle_t event_queue;
    uint8_t command_data;
    i2c_slave_dev_handle_t handle;
} i2c_context_slave;

typedef enum
{
    REQUEST,
    RECEIVE,
} i2c_type_event;

#endif