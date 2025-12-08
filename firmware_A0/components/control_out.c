#include "../global/global.h"

void veriftyModeAndIsEnable() {

    int i;
    
    for (i = 0; i < NUM_OUTPUTS; i++)
    {
        if (outputs[i].enabled == 1)
        {
            if (outputs[i].modeReceivedMaster == 0)
            {

                ledc_set_duty(LEDC_MODE, outputs[i].pwm_channel, outputs[i].voltage_duty);
                ledc_update_duty(LEDC_MODE, outputs[i].pwm_channel);
            }
            else
            {
                ledc_set_duty(LEDC_MODE, outputs[i].pwm_channel, outputs[i].current_duty);
                ledc_update_duty(LEDC_MODE, outputs[i].pwm_channel);
            }
        }
        else 
            break;
        vTaskDelay(pdMS_TO_TICKS(5));
    }
}

void pwmControlSignal(void)
{
    int i;

    veriftyModeAndIsEnable();

    for (;;)
    {
        for (i = 0; i < NUM_OUTPUTS; i++)
        {

            if (outputs[i].enabled == 1)
            {
                if (outputs[i].modeReceivedMaster== 0)
                {

                    ledc_set_duty(LEDC_MODE, outputs[i].pwm_channel, outputs[i].voltage_duty);
                    ledc_update_duty(LEDC_MODE, outputs[i].pwm_channel);

                    outputs[i].voltage_duty += 50;

                    if (outputs[i].voltage_duty >= 7145)
                        outputs[i].voltage_duty = 1112;
                }
                else
                {
                    ledc_set_duty(LEDC_MODE, outputs[i].pwm_channel, outputs[i].current_duty);
                    ledc_update_duty(LEDC_MODE, outputs[i].pwm_channel);

                    outputs[i].current_duty += 50;

                    if (outputs[i].current_duty >= 7145)
                        outputs[i].current_duty = 1112;
                }
            }
            vTaskDelay(pdMS_TO_TICKS(25));
        }
        vTaskDelay(pdMS_TO_TICKS(50));
    }
}