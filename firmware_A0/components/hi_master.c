#include "../includes/hi_master.h"

void hi_master(void)
{
    static bool masterFound = false;

    memset(i2c_ctx->request_cmd_data, ANALOG_IDENTIFIER,
           sizeof(i2c_ctx->request_cmd_data));

    while (!masterFound)
    {
        ESP_LOGW("DEBUG", "BUSCANDO PRIMEIROS COMANDOS...");
        uint8_t len = i2c_slave_read_buffer(
            I2C_SLAVE_NUM,
            i2c_ctx->command_data,
            1,
            50 / portTICK_PERIOD_MS
        );


        if (len == 1 && i2c_ctx->command_data[0] == MASTER_FOUND)
        {

            i2c_slave_write_buffer(
                I2C_SLAVE_NUM,
                i2c_ctx->request_cmd_data,
                sizeof(i2c_ctx->request_cmd_data),
                50 / portTICK_PERIOD_MS
            );
            ESP_LOGW("DEBUG", "MASTER ENCONTROU O SLAVE");
        }
        else if (len == 1 && i2c_ctx->command_data[0] == CERTIFIED)
        {
            ESP_LOGW("DEBUG", "MASTER CERTIFICOU O SLAVE");
            if (!masterFound)
            {
                ESP_LOGI("DEBUG", "CRIANDO TAREFA PRINCIPAL DE POOLING DE DADOS");
                xTaskCreate(i2c_slave_task, "i2c_slave_task", 4096,
                            i2c_ctx, 15, NULL);

                masterFound = true;
            }
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }

}
