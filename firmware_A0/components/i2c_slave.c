#include "../includes/i2c_slave.h"
#include "esp_rom_sys.h"

uint8_t whyChannelToMasterRead(uint8_t channel)
{
    if (channel >= CMD_READ_CH0 && channel <= CMD_READ_CH3)
    {
        uint8_t ch = channel - CMD_READ_CH0;
        return ch;
    }
    return -1;
}

void i2c_slave_task(void *arg)
{
    /*
        ORGANIZE A ESTRUTURA CONDICIONAL DE MODO QUE FIQUE FÁCIL DE ENTENDER E APLICAR NOVAS FUNÇÕES CASO NECESSÁRIO
        FOQUE NO TRIÂNGULO, NO SUCINTO E NÃO NO QUADRADO E COMPLEXO.

        AS FUNÇÕES ABAIXO SÃO APENAS UM ESQUELETO, QUE IRÃO TER SUAS IMPLEMENTAÇÕES REALIZADAS AOS POUCOS, LOGO, ORGANIZE DA MELHOR MANEIRA POSSÍVEL
    */
    uint8_t cmd = 0;
    channel_status channel_state = NON_INITIALIZED;
    static bool writeToMaster = false;
    uint8_t in_channel, mode;
    while (true)
    {

        int len = slave_read_buffer(i2c_ctx->command_data, sizeof(i2c_ctx->command_data));
        if (len > 0)
        {
            if (xSemaphoreTake(xMutexWriteAndReadBuffer, pdMS_TO_TICKS(10)))
            {
                cmd = i2c_ctx->command_data[0];
                i2c_ctx->command_data[0] = 0;
                xSemaphoreGive(xMutexWriteAndReadBuffer);
            }

            action_slave = cmd;

            ESP_LOGI("SLAVE", "Comando recebido: 0x%02X", cmd);

            switch (action_slave)
            {

                // GET

            case CMD_READ_VALUE:
            {
                whyChannelToMasterRead(i2c_ctx->command_data[1]);

                /*
                AQUI HAVERÁ UMA FUNÇÃO AUXILIXAR QUE RETORNARÁ OS DADOS LIDOS JA CONVERTIDOS
                */

                writeToMaster = true;
                break;
            }

            case CMD_READ_MODE:
            {

                break;
            }

            case CMD_READ_ENABLE:
            {

                break;
            }

                // SET

            case CMD_SET_MODE:
            {
                /*Neste case, falta implementar a forma sobre como deverá ser alterado o modo, sabendo que o duty deverá ser regulado diretamente no bare-metal
                    ainda não esta claro a forma de implementar a mudança de modos.
                */
                mode = i2c_ctx->command_data[1];
                in_channel = whyChannelToMasterRead(i2c_ctx->command_data[2]);

                ESP_LOGI("DEBUG", "MODO: %d | Canal: %d", mode, in_channel);

                channel_state = setMode(mode, in_channel);

                if (channel_state != CH_SUCCESS)
                    ESP_LOGE("DEBUG", "ERRO: %d", channel_state);

                break;
            }

            case CMD_SET_DUTY:
            {
                ESP_LOGI("DEBUG", "VO SETA O DUTY CARAIO");

                float data_duty = i2c_ctx->command_data[1];
                in_channel = whyChannelToMasterRead(i2c_ctx->command_data[2]);
                ESP_LOGI("DEBUG", "DUTY: %f | Canal: %d", data_duty, in_channel);
                setDuty(data_duty, in_channel);

                break;
            }

            case CMD_SET_ENABLE:
            {
                /*
                    Aqui haverá a implementação de ativação e desativação de habilitado ou não do canal
                */

                uint8_t enable;

                /* switch (i2c_ctx->command_data[1])
                 {
                 case ENABLE_ON:
                 {
                 }

                 break;

                 case ENABLE_OFF:
                 {

                     break;
                 }

                 default:
                     break;
                 }
                 */
                break;
            }

            default:
                break;
            }

            if (writeToMaster)
            {
                i2c_slave_write_buffer(I2C_SLAVE_NUM, i2c_ctx->request_cmd_data, sizeof(i2c_ctx->request_cmd_data), 10 / portTICK_PERIOD_MS);
                writeToMaster = false;
            }
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }

    vTaskDelete(NULL);
}
