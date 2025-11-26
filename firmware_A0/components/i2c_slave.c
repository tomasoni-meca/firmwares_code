#include "../includes/i2c_slave.h"

bool on_request_cb(i2c_slave_dev_handle_t i2c_slave, const i2c_slave_request_event_data_t *evt_data, void *arg)
{
    
    i2c_type_event evt = REQUEST;
    BaseType_t xTaskWoken = 0;
    xQueueSendFromISR(i2c_ctx->event_queue, &evt, &xTaskWoken);
    return xTaskWoken;
}

bool on_recv_done_cb(i2c_slave_dev_handle_t i2c_slave, const i2c_slave_rx_done_event_data_t *evt_data, void *arg)
{
    
    i2c_type_event evt = RECEIVE;
    BaseType_t xTaskWoken = 0;
    i2c_ctx->command_data = *evt_data->buffer;
    xQueueSendFromISR(i2c_ctx->event_queue, &evt, &xTaskWoken);
    return xTaskWoken;
}

void i2c_slave_task(void *arg)
{
    
    i2c_slave_dev_handle_t handle = (i2c_slave_dev_handle_t)i2c_ctx->handle;

    uint8_t *data_buffer = NULL;
    uint32_t write_len = 0;
    ESP_LOGW("DEBUG", "VO COMEÇA A RODA");
    while (true)
    {
        i2c_type_event evt;
        if (xQueueReceive(i2c_ctx->event_queue, &evt, portMAX_DELAY))
        {
            if (evt == REQUEST)
            {
                // 1) Interpretar comando recebido
                uint8_t cmd = i2c_ctx->command_data;

                // 2) Comportamento simples para testes:
                if (cmd == READ_COMMAND) // READ_STATUS
                {
                    static uint8_t status_resp[4] = {0xAA, 0xBB, 0xCC, 0xDD};
                    data_buffer = status_resp;
                    write_len = 4;
                }
                else if (cmd == WRITE_COMMAND) // CMD_WRITE_LOVE_MESSAGE
                {
                    // Apenas acusar recebimento; não responder nada
                    static uint8_t ok_resp[1] = {0x01};
                    data_buffer = ok_resp;
                    ESP_LOGW("DEBUG", "RECEBI A BENDITA MENSAGEM");
                    write_len = 1;
                }
                else
                {
                    static uint8_t err_resp[1] = {0xFF};
                    data_buffer = err_resp;
                    write_len = 1;
                }

                // 3) Escrever de volta ao master
                uint32_t written = 0;
                while (written < write_len)
                {
                    esp_err_t ret = i2c_slave_write(handle, data_buffer + written, write_len - written, &write_len, 1000);

                    if (ret != ESP_OK || write_len == 0)
                        break;

                    written += write_len;
                }
            }
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
     vTaskDelete(NULL);
}

/*void i2c_slave_task(void *arg)
{
   i2c_context_ctx_slave *context = (i2c_context_slave *)arg;
   i2c_slave_dev_handle_t handle = (i2c_slave_dev_handle_t)context->handle;

   uint8_t zero_buffer[32] = {};
   uint32_t write_len, total_written;
   uint32_t buffer_size = 0;

   while (true) {
       i2c_type_event evt;
       if (xQueueReceive(context->event_queue, &evt, 10) == pdTRUE) {
           if (evt == REQUEST) {
               uint8_t *data_buffer;
               switch (context->command_data) {
               case READ_COMMAND:
                  ESP_LOGI("I2C", "Recebi comando de leitura: %d", context->command_data);
                   break;
               case WRITE_COMMAND:
                   ESP_LOGI("I2C", "Recebi comando de escrita: %d", context->command_data);
                   break;
               default:
                   ESP_LOGE(TAG_DEBUG, "Invalid command");
                   data_buffer = zero_buffer;
                   buffer_size = sizeof(zero_buffer);
                   break;
               }

               total_written = 0;
               while (total_written < buffer_size) {
                   ESP_ERROR_CHECK(i2c_slave_write(handle, data_buffer + total_written, buffer_size - total_written, &write_len, 1000));
                   if (write_len == 0) {
                       ESP_LOGE(TAG_DEBUG, "Write error or timeout");
                       break;
                   }
                   total_written += write_len;
               }
           }
       }
       vTaskDelay(pdMS_TO_TICKS(80));
   }
   vTaskDelete(NULL);
}*/