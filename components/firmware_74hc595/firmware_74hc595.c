#include "firmware_74hc595.h"

#include "esp_rom_sys.h"

#define HC595_DATA_PIN 0
#define HC595_LATCH_PIN 1
#define HC595_CLOCK_PIN 3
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
    [0] = {.red_pin = PIN_OUT_2, .green_pin = PIN_OUT_1},
    [1] = {.red_pin = PIN_OUT_4, .green_pin = PIN_OUT_3},
    [2] = {.red_pin = PIN_OUT_5, .green_pin = PIN_OUT_6},
    [3] = {.red_pin = PIN_OUT_7, .green_pin = PIN_OUT_8},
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

static esp_err_t write_hc595(uint8_t data)
{
   if (xMutex_hc595 == NULL)
   {
      return ESP_ERR_INVALID_STATE;
   }

   if (xSemaphoreTake(xMutex_hc595, portMAX_DELAY) != pdTRUE)
   {
      return ESP_ERR_TIMEOUT;
   }

   gpio_set_level(HC595_LATCH_PIN, 0);

   for (int bit = 7; bit >= 0; bit--)
   {
      gpio_set_level(HC595_DATA_PIN, (data >> bit) & 0x01);
      pulse_clock();
   }

   pulse_latch();
   xSemaphoreGive(xMutex_hc595);
   return ESP_OK;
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

   data_out = HC595_ALL_OUTPUTS_OFF;
   ret = write_hc595(data_out);
   if (ret != ESP_OK)
   {
      return ret;
   }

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

   if (valor)
   {
      data_out &= (uint8_t)~(1U << bit);
   }
   else
   {
      data_out |= (uint8_t)(1U << bit);
   }

   return write_hc595(data_out);
}

esp_err_t shift_write_reg_pin(uint8_t reg_out)
{
   data_out = reg_out;
   return write_hc595(data_out);
}

esp_err_t set_channel_led(int channel, bool enabled)
{
   if (channel < 0 || channel >= CHANNEL_LED_COUNT)
   {
      return ESP_ERR_INVALID_ARG;
   }

   esp_err_t ret = shift_write_single_pin(channel_leds[channel].red_pin, !enabled);
   if (ret != ESP_OK)
   {
      return ret;
   }

   return shift_write_single_pin(channel_leds[channel].green_pin, enabled);
}
