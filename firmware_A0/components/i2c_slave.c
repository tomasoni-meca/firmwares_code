#include "../includes/i2c_slave.h"
#include "esp_rom_sys.h"

void i2c_slave_task(void *arg)
{
    uint8_t tx_data[4] = {0xAA, 0xEE, 0xFF, 0xDD};
    uint8_t rx_cmd[1];

    while (true)
    {

        int len = i2c_slave_read_buffer(I2C_SLAVE_NUM, rx_cmd, 1, 10 / portTICK_PERIOD_MS);

        if (len > 0)
        {
            ESP_LOGI("SLAVE", "Comando recebido: 0x%02X", rx_cmd[0]);
        }

        i2c_slave_write_buffer(I2C_SLAVE_NUM, tx_data, sizeof(tx_data), 10 / portTICK_PERIOD_MS);
    }

    vTaskDelete(NULL);
}
