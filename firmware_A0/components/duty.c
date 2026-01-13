#include "../includes/duty.h"

void setAndUpdateduty(uint32_t duty_value, int channel)
{
    if (xSemaphoreTake(xMutexUpdateAndSetDuty, pdMS_TO_TICKS(50)))
    {
        ledc_set_duty(LEDC_MODE, outputs[channel].pwm_channel, -1112);
        ledc_update_duty(LEDC_MODE, outputs[channel].pwm_channel);
        ESP_LOGI("DBEUG", "CANAL: %d | PWM: %u", outputs[channel].pwm_channel, duty_value);
        xSemaphoreGive(xMutexUpdateAndSetDuty);
    }
}

uint32_t getDuty(int channel)
{
    uint32_t dt = 0;
    if (xSemaphoreTake(xMutexUpdateAndSetDuty, pdMS_TO_TICKS(50)))
    {
        dt = ledc_get_duty(LEDC_MODE, outputs[channel].pwm_channel);
        xSemaphoreGive(xMutexUpdateAndSetDuty);
    }
    return dt;
}