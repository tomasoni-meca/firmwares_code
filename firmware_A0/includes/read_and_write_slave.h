#ifndef READ_AND_WRITE_H
#define READ_AND_WRITE_H

#include "../global/global.h"


int slave_read_buffer(uint8_t *rx_cmd, size_t len);
esp_err_t slave_write_buffer(uint8_t *tx_data);
#endif