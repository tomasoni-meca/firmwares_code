idf_component_register(SRCS "global.c"
  INCLUDE_DIRS "."
  REQUIRES esp_driver_ledc init components
)
