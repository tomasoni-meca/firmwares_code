idf_component_register(SRCS "components/i2c_slave.c" "components/control_out.c" "init/init.c" "global/global.c"
    "Tasks/tasks.c" "components/hi_master.c" "components/read_and_write_slave.c" "components/convert_to_the_output.c"
    "components/duty.c" 
    INCLUDE_DIRS "."
    REQUIRES esp_driver_ledc esp_driver_i2c driver
)
