#include "../includes/hi_master.h"

void hi_master(void)
{
    static bool masterFound = false;
    output_channel_t initial_configs;

    memset(i2c_ctx->request_cmd_data, ANALOG_IDENTIFIER,
           sizeof(i2c_ctx->request_cmd_data));
        

    while (!masterFound)
    {
        ESP_LOGW("DEBUG", "BUSCANDO PRIMEIROS COMANDOS...");
        uint8_t len = slave_read_buffer(i2c_ctx->command_data);

        if (len == 1 && i2c_ctx->command_data[0] == MASTER_FOUND)
        {
            slave_write_buffer(i2c_ctx->request_cmd_data);
            ESP_LOGW("DEBUG", "MASTER ME ENCONTROU");
        }
        else if (len == 1 && i2c_ctx->command_data[0] == CERTIFIED)
        {
            ESP_LOGW("DEBUG", "MASTER ME CERTIFICOU");
            if (!masterFound)
            {
                initial_configs->current_duty = i2c_ctx->command_data[1] | (i2c_ctx->command_data[2] << 8);

                initial_configs->modeReceivedMaster =  i2c_ctx->command_data[3];
                initial_configs->enabled = i2c_ctx->command_data[4];

                ESP_LOGI("DEBUG", "current_duty: %lld | mode: %d | enabled: %d", initial_configs->current_duty, initial_configs->modeReceivedMaster, initial_configs->enabled);
                initializeConfigsToSlave(initial_configs);
                pwm_init_all();
                ESP_LOGI("DEBUG", "CRIANDO TAREFA PRINCIPAL DE POOLING DE DADOS");
                xTaskCreate(i2c_slave_task, "i2c_slave_task", 4096, i2c_ctx, 15, NULL);
                masterFound = true;
            }
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
