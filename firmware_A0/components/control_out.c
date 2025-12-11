#include "../includes/control_out.h"

void configTheRangeToChannel(int channel)
{
    switch (outputs[channel].modeReceivedMaster)
    {
    case MODE_0_10V:
        outputs[channel].range = MAX_0_10V;
        break;

    case MODE_2_10V:
        outputs[channel].range = MAX_2_10V;
        break;

    case MODE_MINUS_10_10V:
        outputs[channel].range = MAX_MINUS_10_10V;
        break;

    case MODE_0_20mA:
        outputs[channel].range = MAX_0_20mA;
        ESP_LOGW("DEBUG", "RANGE CONFIGURADO");
        break;

    case MODE_4_20mA:
        outputs[channel].range = MAX_4_20mA;
        break;

    default:
        ESP_LOGW("DEBUG", "MODO INVÁLIDO");
        break;
    }
}

channel_status setMode(uint8_t mode, uint8_t channel)
{
    if (channel >= NUM_OUTPUTS)
        return CH_INVALID_CHANNEL;

    if (outputs[channel].enabled == 0)
        return CH_DISABLED;

    // Tabela de mensagens por modo
    const char *mode_msg[] = {
        [MODE_0_10V] = "MASTER PEDIU 0 A 10V",
        [MODE_2_10V] = "MASTER PEDIU 2 A 10V",
        [MODE_MINUS_10_10V] = "MASTER PEDIU -10 A 10V",
        [MODE_0_20mA] = "MASTER PEDIU 0 A 20mA",
        [MODE_4_20mA] = "MASTER PEDIU 4 A 20mA"};

    // Verifica se o modo é válido:
    if (mode_msg[mode] == NULL)
    {
        ESP_LOGI("DEBUG", "MODO INVÁLIDO: %d", mode);
        return CH_INVALID_MODE;
    }

    ESP_LOGW("DEBUG", "%s: %d", mode_msg[mode], mode);

    outputs[channel].modeReceivedMaster = mode;
    configTheRangeToChannel(channel);

    return CH_SUCCESS;
}

void pwmControlSignal(int16_t dutyAlvo, int16_t dutyAtual, int channel)
{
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