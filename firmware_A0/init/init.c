#include "init.h"

output_channel_t outputs[NUM_OUTPUTS] = {
    {
        .pwm_channel = LEDC_CHANNEL_0,
        .name = "VOUT_0",
        .mode = 1,
        .gpio_num = 4,
        .voltage_duty = 1112,
        .current_duty = 0,
        .current_voltage = 0.0f,
        .enabled = 1,
    },

    {
        .pwm_channel = LEDC_CHANNEL_1,
        .name = "VOUT_1",
        .mode = 1,
        .gpio_num = 5,
        .voltage_duty = 1112,
        .current_duty = 0,
        .current_voltage = 0.0f,
        .enabled = 1,
    },

    {
        .pwm_channel = LEDC_CHANNEL_2,
        .name = "VOUT_2",
        .mode = 1,
        .gpio_num = 6,
        .voltage_duty = 1112,
        .current_duty = 0,
        .current_voltage = 0.0f,
        .enabled = 1,
    },

    {
        .pwm_channel = LEDC_CHANNEL_3,
        .name = "VOUT_3",
        .mode = 1,
        .gpio_num = 7,
        .voltage_duty = 1112,
        .current_duty = 0,
        .current_voltage = 0.0f,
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
        if (outputs[i].enabled == 1)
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

            ESP_LOGI("PWM", "Canal %s configurado: GPIO%d, Canal PWM %d",
                     outputs[i].name, outputs[i].gpio_num, outputs[i].pwm_channel);
        }
    }
}

void init_i2c()
{
    i2c_slave_dev_handle_t slave_handle = NULL;
    i2c_ctx = malloc(sizeof(i2c_context_slave));
    i2c_ctx->handle = slave_handle;
    i2c_ctx->command_data = 0;

    i2c_ctx->event_queue = xQueueCreate(16, sizeof(i2c_type_event));
    if (!i2c_ctx->event_queue) {
        ESP_LOGE(TAG_DEBUG, "Creating queue failed");
        return;
    }

    i2c_slave_config_t i2c_slv_config = {
        .i2c_port = I2C_SLAVE_NUM,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .scl_io_num = I2C_SLAVE_SCL_IO,
        .sda_io_num = I2C_SLAVE_SDA_IO,
        .slave_addr = ANALOG_SLAVE_ADDR,
        .send_buf_depth = 100,
        .receive_buf_depth = 100,
    };

    ESP_ERROR_CHECK(i2c_new_slave_device(&i2c_slv_config, &i2c_ctx->handle));
    i2c_slave_event_callbacks_t cbs = {
        .on_receive = on_recv_done_cb,
        .on_request = on_request_cb,
    };
    ESP_ERROR_CHECK(i2c_slave_register_event_callbacks(i2c_ctx->handle, &cbs, (void *)i2c_ctx));
   xTaskCreate(i2c_slave_task, "i2c_slave_task", 4096, i2c_ctx, 4, NULL);
}