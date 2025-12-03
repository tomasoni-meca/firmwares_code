#include "firmware_base.h"

void app_main(void)
{
    init_i2c();
    hi_master();

}