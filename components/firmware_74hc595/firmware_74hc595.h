#ifndef FIRM_74HC595_H
#define FIRM_74HC595_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"

#ifdef __cplusplus
extern "C"
{
#endif

/* Saidas logicas Q0..Q7 do 74HC595, numeradas de 1 a 8. */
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
    * @brief Inicializa o 74HC595 e coloca os quatro canais em vermelho.
    */
   esp_err_t init_74hc595(void);

   /**
    * @brief Altera uma saida logica do 74HC595.
    *
    * @param pin Saida entre PIN_OUT_1 e PIN_OUT_8.
    * @param valor 1 liga a saida e 0 desliga. O driver trata o nivel ativo baixo.
    */
   esp_err_t shift_write_single_pin(int pin, int valor);

   /**
    * @brief Atualiza o LED do canal: verde quando habilitado e vermelho quando desabilitado.
    */
   esp_err_t set_channel_led(int channel, bool enabled);

#ifdef __cplusplus
}
#endif
#endif // FIRM_74HC595_H
