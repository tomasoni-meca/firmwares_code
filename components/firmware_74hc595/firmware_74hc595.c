#include "firmware_74hc595.h"

#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"

#define HC595_DATA_PIN 0
#define HC595_LATCH_PIN 1
#define HC595_CLOCK_PIN 3
#define HC595_ALL_OUTPUTS_ON 0x00
#define HC595_ALL_OUTPUTS_OFF ((uint8_t)((1U << HC595_OUTPUTS) - 1U))
#define CHANNEL_LED_COUNT 4

static SemaphoreHandle_t xMutex_hc595 = NULL;
static uint8_t data_out = 0;

typedef struct
{
   int red_pin;
   int green_pin;
} channel_led_t;

static const channel_led_t channel_leds[CHANNEL_LED_COUNT] = {
    [0] = {.red_pin = PIN_OUT_3, .green_pin = PIN_OUT_2},
    [1] = {.red_pin = PIN_OUT_5, .green_pin = PIN_OUT_4},
    [2] = {.red_pin = PIN_OUT_6, .green_pin = PIN_OUT_7},
    [3] = {.red_pin = PIN_OUT_8, .green_pin = PIN_OUT_1},
};

static void pulse_latch(void)
{
   gpio_set_level(HC595_LATCH_PIN, 1);
   esp_rom_delay_us(1);
   gpio_set_level(HC595_LATCH_PIN, 0);
   esp_rom_delay_us(1);
}

static void pulse_clock(void)
{
   gpio_set_level(HC595_CLOCK_PIN, 1);
   esp_rom_delay_us(1);
   gpio_set_level(HC595_CLOCK_PIN, 0);
   esp_rom_delay_us(1);
}

static esp_err_t lock_hc595(void)
{
   if (xMutex_hc595 == NULL)
   {
      return ESP_ERR_INVALID_STATE;
   }

   if (xSemaphoreTake(xMutex_hc595, portMAX_DELAY) != pdTRUE)
   {
      return ESP_ERR_TIMEOUT;
   }

   return ESP_OK;
}

static void write_hc595_unlocked(uint8_t data)
{
   gpio_set_level(HC595_LATCH_PIN, 0);

   for (int bit = 7; bit >= 0; bit--)
   {
      gpio_set_level(HC595_DATA_PIN, (data >> bit) & 0x01);
      pulse_clock();
   }

   pulse_latch();
}

esp_err_t init_74hc595(void)
{
   if (xMutex_hc595 == NULL)
   {
      xMutex_hc595 = xSemaphoreCreateMutex();
      if (xMutex_hc595 == NULL)
      {
         return ESP_ERR_NO_MEM;
      }
   }

   gpio_config_t io_conf = {
       .pin_bit_mask = (1ULL << HC595_DATA_PIN) |
                       (1ULL << HC595_CLOCK_PIN) |
                       (1ULL << HC595_LATCH_PIN),
       .mode = GPIO_MODE_OUTPUT,
       .pull_up_en = GPIO_PULLUP_DISABLE,
       .pull_down_en = GPIO_PULLDOWN_DISABLE,
       .intr_type = GPIO_INTR_DISABLE,
   };

   esp_err_t ret = gpio_config(&io_conf);
   if (ret != ESP_OK)
   {
      return ret;
   }

   gpio_set_level(HC595_DATA_PIN, 0);
   gpio_set_level(HC595_CLOCK_PIN, 0);
   gpio_set_level(HC595_LATCH_PIN, 0);

   ret = lock_hc595();
   if (ret != ESP_OK)
   {
      return ret;
   }

   data_out = HC595_ALL_OUTPUTS_ON;
   write_hc595_unlocked(data_out);
   xSemaphoreGive(xMutex_hc595);

   for (int channel = 0; channel < CHANNEL_LED_COUNT; channel++)
   {
      ret = set_channel_led(channel, false);
      if (ret != ESP_OK)
      {
         return ret;
      }
   }

   return ESP_OK;
}

esp_err_t shift_write_single_pin(int pin, int valor)
{
   if (pin < PIN_OUT_1 || pin > PIN_OUT_8)
   {
      return ESP_ERR_INVALID_ARG;
   }

   uint8_t bit = (uint8_t)(pin - 1);
   esp_err_t ret = lock_hc595();
   if (ret != ESP_OK)
   {
      return ret;
   }

   if (valor)
   {
      data_out &= (uint8_t)~(1U << bit);
   }
   else
   {
      data_out |= (uint8_t)(1U << bit);
   }

   write_hc595_unlocked(data_out);
   xSemaphoreGive(xMutex_hc595);
   return ESP_OK;
}

esp_err_t set_channel_led(int channel, bool enabled)
{
   if (channel < 0 || channel >= CHANNEL_LED_COUNT)
   {
      return ESP_ERR_INVALID_ARG;
   }

   uint8_t red_mask = (uint8_t)(1U << (channel_leds[channel].red_pin - 1));
   uint8_t green_mask = (uint8_t)(1U << (channel_leds[channel].green_pin - 1));
   esp_err_t ret = lock_hc595();
   if (ret != ESP_OK)
   {
      return ret;
   }

   if (enabled)
   {
      data_out |= red_mask;
      data_out &= (uint8_t)~green_mask;
   }
   else
   {
      data_out &= (uint8_t)~red_mask;
      data_out |= green_mask;
   }

   write_hc595_unlocked(data_out);
   xSemaphoreGive(xMutex_hc595);
   return ESP_OK;
}
