#ifndef FIRM_74HC595_H
#define FIRM_74HC595_H

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "esp_system.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "freertos/queue.h"

#ifdef __cplusplus
extern "C"
{
#endif

/**
 * pinos de saidas digitais externos";
 */
#define PIN_OUT_1 1
#define PIN_OUT_2 2
#define PIN_OUT_3 3
#define PIN_OUT_4 4
#define PIN_OUT_5 5
#define PIN_OUT_6 6
#define PIN_OUT_7 7
#define PIN_OUT_8 8
#define HC595_OUTPUTS 8

   /**
    * @brief inicializa os I/0 utilizado pelos shift
    */
   esp_err_t init_74hc595(void);

   /**
    * @brief faz a escrita de uma unica saida do shift
    *
    * @param pin escolha do pin de de saida que deseja alterar o estado
    * @param valor escolha do estado que deseja colocar na saida 0 nivel baixo e 1 nivel alto
    */
   esp_err_t shift_write_single_pin(int pin, int valor);

   /**
    * @brief escreve o byte bruto nas saidas do shift
    *
    * @param reg_out valor com todos os bits das saidas. Bit 0 = saida 1, bit 7 = saida 8.
    */
   esp_err_t shift_write_reg_pin(uint8_t reg_out);


   esp_err_t set_channel_led(int channel, bool enabled);

#ifdef __cplusplus
}
#endif
#endif // FIRM_74HC595_H
