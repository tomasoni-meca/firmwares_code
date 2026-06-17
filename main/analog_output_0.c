
#include "analog_out/analog_out.h"
#include "firmware_74hc595/firmware_74hc595.h"
#include "i2c_comm/i2c_comm.h"
#include "esp_err.h"
#include "esp_log.h"

static const char *TAG = "APP";

void app_main(void)
{
    esp_err_t ret;

    ret = analog_outputs_init();
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Erro ao iniciar saidas analogicas: %s", esp_err_to_name(ret));
        return;
    }

    ret = init_74hc595();
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Erro ao iniciar 74HC595: %s", esp_err_to_name(ret));
        return;
    }

    /*ret = i2c_comm_init();
    if (ret != ESP_OK)
    {
        ESP_LOGE(TAG, "Erro ao iniciar I2C slave: %s", esp_err_to_name(ret));
        return;
    }*/

    ESP_LOGI(TAG, "Analog output slave iniciado");

    while (1)
    {
        analog_output_set_enable(0, false);
         analog_output_set_enable(1, true);
         analog_output_set_enable(2, false);
         analog_output_set_enable(3, true);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
