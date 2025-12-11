#include "../includes/duty.h"

void setAndUpdateduty(int16_t duty_value, int channel)
{
    if (xSemaphoreTake(xMutexUpdateAndSetDuty, pdMS_TO_TICKS(50)))
    {
        ledc_set_duty(LEDC_MODE, channel, duty_value);
        ledc_update_duty(LEDC_MODE, channel);
        xSemaphoreGive(xMutexUpdateAndSetDuty);
    }
}

uint32_t getDuty(int channel)
{
    if (xSemaphoreTake(xMutexUpdateAndSetDuty, pdMS_TO_TICKS(50)))
    {
        uint32_t dt = ledc_get_duty(LEDC_MODE, channel);
        xSemaphoreGive(xMutexUpdateAndSetDuty);
    }
    return dt;
}