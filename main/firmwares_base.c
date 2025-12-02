#include "firmware_base.h"

void app_main(void)
{
    pwm_init_all();
    init_i2c();
    
    vTaskDelay(pdMS_TO_TICKS(10));
    hi_master();
    
}