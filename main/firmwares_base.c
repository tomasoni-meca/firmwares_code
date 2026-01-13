#include "firmware_base.h"

void app_main(void)
{
    init_i2c();
    pwm_init_all();
    //hi_master();
    int i;
    
    for (;;)
    {
        for (i = 0; i < NUM_OUTPUTS; i++)
        {

                // outputs[i].current_voltage = read_voltage(i, &outputs[i]);

                // outputs[i].current_duty = pid_control(outputs[i].current_voltage, &outputs[i].pid);
               

                    ledc_set_duty(LEDC_MODE, outputs[i].pwm_channel, 1112);
                    ledc_update_duty(LEDC_MODE, outputs[i].pwm_channel);

                    outputs[i].voltage_duty += 250;

                    // Limitar duty cycle
                    if (outputs[i].voltage_duty >= 7145)
                        outputs[i].voltage_duty = 1112;
                vTaskDelay(pdMS_TO_TICKS(100));
        }
        vTaskDelay(pdMS_TO_TICKS(200));
    }
}