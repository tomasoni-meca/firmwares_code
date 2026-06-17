#ifndef DATA_OUT_H
#define DATA_OUT_H

#include <stdbool.h>
#include <stdio.h>
#include "driver/ledc.h"
#include "esp_err.h"
#include "sdkconfig.h"
#include "esp_pm.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include <freertos/semphr.h>

#define NUM_OUTPUTS 4
#define LEDC_TIMER LEDC_TIMER_0
#define LEDC_SPEED_MODE LEDC_LOW_SPEED_MODE
#define LEDC_OUTPUT_IO (4) // Define the output GPIO
#define LEDC_CHANNEL LEDC_CHANNEL_0
#define LEDC_DUTY_RES LEDC_TIMER_13_BIT // Set duty resolution to 13 bits
#define LEDC_DUTY_MAX ((1U << LEDC_DUTY_RES) - 1U)
#define LEDC_DUTY 0
#if CONFIG_PM_ENABLE
#define LEDC_CLK_SRC LEDC_USE_RC_FAST_CLK // choose a clock source that can maintain during light sleep
#define LEDC_FREQUENCY (400)              // Frequency in Hertz. Set frequency at 400 Hz
#else
#define LEDC_CLK_SRC LEDC_AUTO_CLK
#define LEDC_FREQUENCY (1000) // Frequency in Hertz.
#endif

#define I2C_SCL_GPIO 18
#define I2C_SDA_GPIO 19

typedef enum
{
  ANALOG_OUTPUT_TYPE_VOUT,
  ANALOG_OUTPUT_TYPE_IOUT,
  ANALOG_OUTPUT_TYPE_COUNT
} analog_output_type_t;

typedef enum
{
  ANALOG_OUTPUT_VOLTAGE_RANGE_0_10V,
  ANALOG_OUTPUT_VOLTAGE_RANGE_2_10V,
  ANALOG_OUTPUT_VOLTAGE_RANGE_COUNT
} analog_output_voltage_range_t;

typedef enum
{
  ANALOG_OUTPUT_CURRENT_RANGE_0_20MA,
  ANALOG_OUTPUT_CURRENT_RANGE_4_20MA,
  ANALOG_OUTPUT_CURRENT_RANGE_COUNT
} analog_output_current_range_t;

typedef struct
{
  int channel;
  int enable;
  int gpio_num;
  const char *tag;
  analog_output_type_t active_type;
  analog_output_voltage_range_t voltage_range;
  analog_output_current_range_t current_range;
  uint32_t duty;
  uint32_t applied_duty;
} output_channel_t;

extern output_channel_t outputs[NUM_OUTPUTS];

void ledc_init(void);

#endif
