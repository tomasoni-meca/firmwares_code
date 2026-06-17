
#include "analog_out/analog_out.h"
#include "i2c_comm/i2c_comm.h"
#include "esp_err.h"
#include "esp_log.h"

static const char *TAG = "APP";

typedef struct
{
    uint32_t duty;
    uint32_t expected_mv;
} voltage_test_point_t;

static const voltage_test_point_t voltage_test_points[] = {
    {.duty = 4915, .expected_mv = 2000},
    {.duty = 5734, .expected_mv = 4000},
    {.duty = 6553, .expected_mv = 6000},
    {.duty = 7372, .expected_mv = 8000},
    {.duty = 8191, .expected_mv = 10000},
};

void app_main(void)
{
    esp_err_t ret;
    const int test_channel = 1;

    ret = analog_outputs_init();
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Erro ao iniciar saidas analogicas: %s", esp_err_to_name(ret));
        return;
    }

    /*ret = i2c_comm_init();
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Erro ao iniciar I2C slave: %s", esp_err_to_name(ret));
        return;
    }*/

    ret = analog_output_set_mode(
        test_channel,
        ANALOG_OUTPUT_TYPE_VOUT,
        ANALOG_OUTPUT_VOLTAGE_RANGE_2_10V);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Erro ao configurar canal %d como VOUT 2-10V: %s",
                 test_channel,
                 esp_err_to_name(ret));
        return;
    }

    ret = analog_output_set_raw_offset(
        test_channel,
        ANALOG_OUTPUT_TYPE_VOUT,
        ANALOG_OUTPUT_VOLTAGE_RANGE_2_10V,
        0);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Erro ao configurar offset bruto do canal %d: %s",
                 test_channel,
                 esp_err_to_name(ret));
        return;
    }

    size_t point_index = 0;

    while (1) {
        const voltage_test_point_t *point = &voltage_test_points[point_index];

        ret = analog_output_set_value(test_channel, point->duty);
        if (ret != ESP_OK) {
            ESP_LOGW(TAG, "Erro ao aplicar duty bruto %lu no canal %d: %s",
                     (unsigned long)point->duty,
                     test_channel,
                     esp_err_to_name(ret));
        } else {
            ESP_LOGI(TAG,
                     "Teste VOUT 2-10V | canal %d | duty bruto: %lu | esperado: %lu mV",
                     test_channel,
                     (unsigned long)point->duty,
                     (unsigned long)point->expected_mv);
        }

        point_index++;
        if (point_index >= (sizeof(voltage_test_points) / sizeof(voltage_test_points[0]))) {
            point_index = 0;
        }

        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}
