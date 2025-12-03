#include "../includes/i2c_slave.h"
#include "esp_rom_sys.h"

void i2c_slave_task(void *arg)
{
    /*uint8_t tx_data[4] = {0xAA, 0xEE, 0xFF, 0xDD};
    uint8_t rx_cmd[1];*/

    while (true)
    {

        int len = slave_read_buffer(i2c_ctx->command_data);

        if (len > 0)
        {
            ESP_LOGI("SLAVE", "Comando recebido: 0x%02X", i2c_ctx->command_data[0]);

            switch (i2c_ctx->command_data[0])
            {
            case MODE_0_20mA:
            
            break;

            case MODE_4_20mA:
                break;

            case MODE_0_10V:
                break;

            case MODE_2_10V:
                break;

            case MODE_MINUS_10_10V:
                break;

            default:
                break;
            }

            if (xSemaphoreTake(xMutexWriteAndReadBuffer, pdMS_TO_TICKS(10)))
            {
                i2c_ctx->command_data[0] = 0;
                xSemaphoreGive(xMutexWriteAndReadBuffer);
            }
        }
        // i2c_slave_write_buffer(I2C_SLAVE_NUM, tx_data, sizeof(tx_data), 10 / portTICK_PERIOD_MS);
        vTaskDelay(pdMS_TO_TICKS(20));
    }

    vTaskDelete(NULL);
}
