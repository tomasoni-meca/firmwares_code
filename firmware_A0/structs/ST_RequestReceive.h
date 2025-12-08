#ifndef ST_REQUESTRECEIVE_H
#define ST_REQUESTRECEIVE_H

#include "../global/global.h"

typedef struct
{
    uint8_t analog_data_buffer[5];
    uint8_t analog_received_buffer[sizeof(int)];
    uint8_t request_cmd_data[1];
    uint8_t command_data[5];
} i2c_context_slave;

typedef enum
{
    NON_INITIALIZED,

    CMD_SET_MODE = 0x01,   // muda modo (tensão/corrente)
    CMD_SET_ENABLE = 0x02, // habilita/desabilita canal
    CMD_SET_DUTY = 0x03,   // altera duty/output

    // ====== GET / READ CONFIG STATUS ======
    CMD_READ_VALUE = 0x10,
    CMD_READ_MODE = 0x11,
    CMD_READ_ENABLE = 0x12,

    // ====== READ ANALOG CHANNELS (0x40–0x4F) ======
    CMD_READ_CH0 = 0x40,
    CMD_READ_CH1 = 0x41,
    CMD_READ_CH2 = 0x42,
    CMD_READ_CH3 = 0x43,
} slave_mode_execution_t;

#endif