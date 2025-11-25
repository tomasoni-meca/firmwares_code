idf_component_register(SRCS "init.c"
    INCLUDE_DIRS "."
    REQUIRES esp_driver_ledc esp_driver_i2c global
)