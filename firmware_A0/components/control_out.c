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

void setDuty(float value, uint8_t channel)
{
    float normalizedDuty = normalized_out(value, outputs[channel].range);

    uint32_t finalDuty = (uint32_t)(normalizedDuty * 8191);
    uint32_t actualDuty = getDuty(channel);
    ESP_LOGI("DEBUG", "VALOR DE  FINAL DUTY: %u | ACTUAL DUTY: %u | NORMALIZED: %f", finalDuty, actualDuty, normalizedDuty);
    pwmControlSignal(finalDuty, actualDuty, channel);
}

void pwmControlSignal(uint32_t dutyTarget, uint32_t dutyAtual, int channel)
{
    const uint32_t DUTY_MAX = 8191;
    const uint32_t duty_step = 800;
    const uint32_t bandaMorta = 200;

    int64_t erro;
    int64_t erroAbs;

    while (1)
    {
        // erro SEM underflow
        erro = (int64_t)dutyTarget - (int64_t)dutyAtual;
        erroAbs = llabs(erro);

        if (erroAbs <= bandaMorta)
            break;

        if (erro > 0)
            dutyAtual += duty_step;
        else
            dutyAtual -= duty_step;

        // saturação ANTES de aplicar
        if (dutyAtual > dutyTarget)
            dutyAtual = dutyTarget;

        
        setAndUpdateduty(0, channel);

        ESP_LOGI("DEBUG",
                 "DUTY ATUAL: %u | ERRO: %lld",
                 dutyAtual, erro);

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}