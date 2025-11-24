idf_component_register(SRCS "control_out.c" "i2c_slave.c"
  REQUIRES esp_driver_ledc global
)
