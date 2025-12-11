#include "../includes/read_and_write_slave.h"

int slave_read_buffer(uint8_t *rx_cmd, size_t len)
{
    int data_received = 0;

    if (xSemaphoreTake(xMutexWriteAndReadBuffer, pdMS_TO_TICKS(50)))
    {
        data_received = i2c_slave_read_buffer(I2C_SLAVE_NUM, rx_cmd, len, 50 / portTICK_PERIOD_MS);

        xSemaphoreGive(xMutexWriteAndReadBuffer);
    }
    return data_received;
}

esp_err_t slave_write_buffer(uint8_t *tx_data)
{
    if (xSemaphoreTake(xMutexWriteAndReadBuffer, pdMS_TO_TICKS(50)))
    {
      esp_err_t  ret = i2c_slave_write_buffer(I2C_SLAVE_NUM, tx_data, sizeof(tx_data), 50 / portTICK_PERIOD_MS);

        xSemaphoreGive(xMutexWriteAndReadBuffer);
        return ret;
    }
    return ESP_FAIL;
}
