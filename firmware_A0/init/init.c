#include "init.h"

output_channel_t outputs[NUM_OUTPUTS] = {
    {
        .pwm_channel = LEDC_CHANNEL_0,
        .tag = "VOUT_0",
        .mode = 1,
        .gpio_num = 4,
        .voltage_duty = 1112,
        .current_duty = 0,
        .enabled = 1,
    },

    {
        .pwm_channel = LEDC_CHANNEL_1,
        .tag = "VOUT_1",
        .mode = 1,
        .gpio_num = 5,
        .voltage_duty = 1112,
        .current_duty = 0,
        .enabled = 1,
    },

    {
        .pwm_channel = LEDC_CHANNEL_2,
        .tag = "VOUT_2",
        .mode = 1,
        .gpio_num = 6,
        .voltage_duty = 1112,
        .current_duty = 0,
        .enabled = 1,
    },

    {
        .pwm_channel = LEDC_CHANNEL_3,
        .tag = "VOUT_3",
        .mode = 1,
        .gpio_num = 7,
        .voltage_duty = 1112,
        .current_duty = 0,
        .enabled = 1,
    },
};

void pwm_init_all(void)
{
    // Configurar timer (comum a todos os canais)
    ledc_timer_config_t ledc_timer = {
        .speed_mode = LEDC_LOW_SPEED_MODE,
        .timer_num = LEDC_TIMER,
        .duty_resolution = LEDC_DUTY_RES,
        .freq_hz = LEDC_FREQUENCY,
        .clk_cfg = LEDC_AUTO_CLK};
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer));

    // Configurar cada canal PWM individualmente
    for (int i = 0; i < NUM_OUTPUTS; i++)
    {

        ledc_channel_config_t ledc_channel = {
            .speed_mode = LEDC_MODE,
            .channel = outputs[i].pwm_channel,
            .timer_sel = LEDC_TIMER,
            .intr_type = LEDC_INTR_DISABLE,
            .gpio_num = outputs[i].gpio_num,
            .duty = outputs[i].current_duty,
            .hpoint = 0};
        ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel));
    }
}

void init_i2c()
{
    i2c_ctx = malloc(sizeof(i2c_context_slave));
    memset(i2c_ctx->analog_data_buffer, 0, sizeof(i2c_ctx->analog_data_buffer));
    memset(i2c_ctx->command_data, 0, sizeof(i2c_ctx->command_data));
    memset(i2c_ctx->analog_received_buffer, 0, sizeof(i2c_ctx->analog_received_buffer));
    memset(i2c_ctx->request_cmd_data, 0, sizeof(i2c_ctx->request_cmd_data));

    i2c_config_t conf_slave = {
        .sda_io_num = I2C_SLAVE_SDA_IO,
        .sda_pullup_en = GPIO_PULLUP_ENABLE,
        .scl_io_num = I2C_SLAVE_SCL_IO,
        .scl_pullup_en = GPIO_PULLUP_ENABLE,
        .mode = I2C_MODE_SLAVE,
        .slave.addr_10bit_en = 0,
        .slave.slave_addr = ANALOG_SLAVE_ADDR,
    };

    ESP_ERROR_CHECK(i2c_param_config(I2C_SLAVE_NUM, &conf_slave));
    ESP_ERROR_CHECK(i2c_driver_install(I2C_SLAVE_NUM, I2C_MODE_SLAVE,
                                       128,
                                       128,
                                       0));

    xMutexWriteAndReadBuffer = xSemaphoreCreateMutex();
}