#include "../global/global.h"

channel_status veriftyModeAndIsEnable(uint8_t mode, uint8_t channel)
{
    if (channel >= NUM_OUTPUTS)
        return CH_INVALID_CHANNEL;

    if (outputs[channel].enabled == 0)
        return CH_DISABLED;

    switch (mode)
    {

    case MODE_0_10V:
        ESP_LOGW("DEBUG", "MASTER PEDIU 0 A 10V: %d", mode);
        break;

    case MODE_2_10V:
        ESP_LOGW("DEBUG", "MASTER PEDIU 2 A 10V: %d", mode);
        break;

    case MODE_MINUS_10_10V:
        ESP_LOGW("DEBUG", "MASTER PEDIU -10 A 10V: %d", mode);
        break;  

    case MODE_0_20mA:
        ESP_LOGW("DEBUG", "MASTER PEDIU 0 A 20mA: %d", mode);
        break;

    case MODE_4_20mA:
        ESP_LOGW("DEBUG", "MASTER PEDIU 4 A 20mA: %d", mode);
        break;

    default:

        break;
    }

    return CH_SUCCESS;
}

void pwmControlSignal(int16_t dutyAlvo, int16_t dutyAtual, int channel)
{
    /*
        Aqui nesta função haverá a alteração de duty com base no modo escolhido, lembrando que apenas uma variável irá aumentar ou diminuir o duty.
        Neste caso iremos realizar o calculo da banda morta para chegarmos onde queremos com relação ao valor de saída analógica
        uma variável chamada genéricamente de "duty" irá ser alterada a cada ciclo do laço enquanto para realizar a alteração deste valor
    */
    int16_t erroMAx = dutyAlvo - dutyAtual;
    int16_t duty_step = 1112;
    int16_t dutyAnterior = 0;
    int bandaMorta = 200;

    while (abs(erroMAx) > bandaMorta)
    {
        if (erroMAx > 0)
            dutyAtual += 1112;
        else
           dutyAtual -= 1112;

        if (dutyAtual != dutyAnterior)
        {
            setAndUpdateduty(dutyAtual, channel);
            dutyAnterior = dutyAtual;
        }

        erroMAx = dutyAlvo - dutyAtual;

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}