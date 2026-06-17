#include "init.h"

output_channel_t outputs[NUM_OUTPUTS] = {

    {
        .channel = LEDC_CHANNEL_0,
        .tag = "OUT_1",
        .enable = 1,
        .gpio_num = 5,
        .duty = LEDC_DUTY,
        .applied_duty = LEDC_DUTY,
    },

    {
        .channel = LEDC_CHANNEL_1,
        .tag = "OUT_2",
        .enable = 1,
        .gpio_num = 4,
        .duty = LEDC_DUTY,
        .applied_duty = LEDC_DUTY,
    },

    {
        .channel = LEDC_CHANNEL_2,
        .tag = "OUT_3",
        .enable = 1,
        .gpio_num = 7,
        .duty = LEDC_DUTY,
        .applied_duty = LEDC_DUTY,
    },

    {
        .channel = LEDC_CHANNEL_3,
        .tag = "OUT_4",
        .enable = 1,
        .gpio_num = 6,
        .duty = LEDC_DUTY,
        .applied_duty = LEDC_DUTY,
    },

};

void ledc_init(void)
{
    ledc_timer_config_t ledc_timer = {
        .speed_mode = LEDC_SPEED_MODE,
        .duty_resolution = LEDC_DUTY_RES,
        .timer_num = LEDC_TIMER,
        .freq_hz = LEDC_FREQUENCY,
        .clk_cfg = LEDC_CLK_SRC,
    };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    for (int i = 0; i < NUM_OUTPUTS; i++)
    {

        ledc_channel_config_t out_conf = {
            .speed_mode = LEDC_SPEED_MODE,
            .channel = outputs[i].channel,
            .timer_sel = LEDC_TIMER,
            .gpio_num = outputs[i].gpio_num,
            .duty = outputs[i].applied_duty,
            .hpoint = 0,
        };
        ESP_ERROR_CHECK(ledc_channel_config(&out_conf));
    }
}
