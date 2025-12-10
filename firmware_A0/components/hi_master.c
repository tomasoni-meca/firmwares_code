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

        if (len >= 1 && i2c_ctx->command_data[0] == MASTER_FOUND)
        {
            slave_write_buffer(i2c_ctx->request_cmd_data);
            ESP_LOGW("DEBUG", "MASTER ME ENCONTROU");
        }
        else if (len >= 1 && i2c_ctx->command_data[0] == CERTIFIED)
        {
            ESP_LOGW("DEBUG", "MASTER ME CERTIFICOU");
            if (!masterFound)
            {
                uint8_t temp[5]; // ou o tamanho real do comando
                if (xSemaphoreTake(xMutexWriteAndReadBuffer, pdMS_TO_TICKS(10)))
                {
                    ESP_LOGI("MASTER", "Enviado para slave: [%02X][%02X][%02X][%02X][%02X]",
                             i2c_ctx->command_data[0], i2c_ctx->command_data[1], i2c_ctx->command_data[2], i2c_ctx->command_data[3], i2c_ctx->command_data[4]);
                    memcpy(temp, i2c_ctx->command_data, 5);
                    xSemaphoreGive(xMutexWriteAndReadBuffer);

                    // Agora só usa temp[] — nunca mais i2c_ctx->command_data[]
                    initial_configs.modeReceivedMaster = temp[3];
                    initial_configs.current_duty = temp[1] | (temp[2] << 8);

                    ESP_LOGW("DEBUG",
                             "comando: %d | enabled: %d",
                             initial_configs.enabled,
                             temp[4]);

                    initial_configs.enabled = temp[4];

                    ESP_LOGI("DEBUG",
                             "current_duty: %d | mode: %d | enabled: %d",
                             initial_configs.current_duty,
                             initial_configs.modeReceivedMaster,
                             initial_configs.enabled);

                    ESP_LOGE("DEBUG2",
                             "comando: %d | enabled: %d",
                             initial_configs.enabled,
                             temp[4]);
                }
                initializeConfigsToSlave(initial_configs);
                pwm_init_all();

                ESP_LOGI("DEBUG", "CRIANDO TAREFA PRINCIPAL DE POOLING DE DADOS");
                ESP_LOGI("MASTER", "Enviado para slave: [%02X][%02X][%02X][%02X][%02X]",
                         i2c_ctx->command_data[0], i2c_ctx->command_data[1], i2c_ctx->command_data[2], i2c_ctx->command_data[3], i2c_ctx->command_data[4]);
                xTaskCreate(i2c_slave_task, "i2c_slave_task", 4096, i2c_ctx, 15, NULL);
                masterFound = true;
            }
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}
