#include "../includes/i2c_slave.h"

bool on_request_cb(i2c_slave_dev_handle_t i2c_slave, const i2c_slave_request_event_data_t *evt_data, void *arg)
{
    i2c_context_slave *context = (i2c_context_slave *)arg;
    i2c_type_event evt = REQUEST;
    BaseType_t xTaskWoken = 0;
    xQueueSendFromISR(context->event_queue, &evt, &xTaskWoken);
    return xTaskWoken;
}

bool on_recv_done_cb(i2c_slave_dev_handle_t i2c_slave, const i2c_slave_rx_done_event_data_t *evt_data, void *arg)
{
    i2c_context_slave *context = (i2c_context_slave *)arg;
    i2c_type_event evt = RECEIVE;
    BaseType_t xTaskWoken = 0;
    context->command_data = *evt_data->buffer;
    xQueueSendFromISR(context->event_queue, &evt, &xTaskWoken);
    return xTaskWoken;
}


 void i2c_slave_task(void *arg)
{
    i2c_context_slave *context = (i2c_context_slave *)arg;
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
                    /*ESP_LOGE(TAG_DEBUG, "Invalid command");
                    data_buffer = zero_buffer;
                    buffer_size = sizeof(zero_buffer);*/
                    break;
                }

                /*total_written = 0;
                while (total_written < buffer_size) {
                    ESP_ERROR_CHECK(i2c_slave_write(handle, data_buffer + total_written, buffer_size - total_written, &write_len, 1000));
                    if (write_len == 0) {
                        ESP_LOGE(TAG_DEBUG, "Write error or timeout");
                        break;
                    }
                    total_written += write_len;
                }*/
            }
        }
        vTaskDelay(pdMS_TO_TICKS(80));
    }
    vTaskDelete(NULL);
}