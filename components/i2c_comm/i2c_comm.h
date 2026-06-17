#ifndef I2C_COMM_H
#define I2C_COMM_H

#include <stddef.h>
#include <stdint.h>
#include "esp_err.h"
#include "analog_out/analog_out.h"

typedef enum
{
  I2C_CMD_SET_VALUE = 0x01,
  I2C_CMD_SET_ENABLE = 0x02,
  I2C_CMD_SET_MODE = 0x03,
  I2C_CMD_SET_RAW_OFFSET = 0x04,
} i2c_command_t;

typedef struct
{
  uint8_t data[16];
  size_t len;
} i2c_rx_msg_t;

esp_err_t i2c_comm_init(void);

#endif
