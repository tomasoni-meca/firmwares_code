#ifndef I2C_SLAVE_H
#define I2C_SLAVE_H

#include "../global/global.h"
#include "../structs/ST_RequestReceive.h"

//bool on_request_cb(i2c_slave_dev_handle_t i2c_slave, const i2c_slave_request_event_data_t *evt_data, void *arg);
//bool on_recv_done_cb(i2c_slave_dev_handle_t i2c_slave, const i2c_slave_rx_done_event_data_t *evt_data, void *arg);
void initilizeStructData(i2c_context_slave *i2c_context);
void i2c_slave_task(void *arg);
//void slave_task(void *arg);
#endif