#include "firmware_base.h"

void app_main(void)
{
    pwm_init_all();
    init_i2c();
    
}