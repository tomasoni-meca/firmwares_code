idf_component_register(SRCS "init/init.c" "analog_out/analog_out.c" "i2c_comm/i2c_comm.c" "firmware_74hc595/firmware_74hc595.c"
                    INCLUDE_DIRS "."
                    REQUIRES driver esp_pm
                    )
