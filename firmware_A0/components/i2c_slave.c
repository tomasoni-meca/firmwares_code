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
    /*uint8_t tx_data[4] = {0xAA, 0xEE, 0xFF, 0xDD};
    uint8_t rx_cmd[1];*/

    /*
        ORGANIZE A ESTRUTURA CONDICIONAL DE MODO QUE FIQUE FÁCIL DE ENTENDER E APLICAR NOVAS FUNÇÕES CASO NECESSÁRIO
        FOQUE NO TRIÂNGULO, NO SUCINTO E NÃO NO QUADRADO E COMPLEXO.
        
        AS FUNÇÃO ABAIXO É APENAS UM ESQUELETO, QUE IRÁ TER SUAS IMPLEMENTAÇÕES REALIZADAS AOS POUCOS, LOGO, ORGANIZE DA MELHOR MANEIRA POSSÍVEL 
    */

    while (true)
    {
        uint8_t cmd;
        static bool writeToMaster = false;

        int len = slave_read_buffer(i2c_ctx->command_data);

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
                uint8_t mode_channel;
                mode_in_channel = whyChannelToMasterRead(i2c_ctx->command_data[2]);

                switch (i2c_ctx->command_data[1])
                {

                case MODE_0_10V:

                    break;

                case MODE_2_10V:

                    break;

                case MODE_MINUS_10_10V:

                    break;

                case MODE_0_20mA:

                    break;

                case MODE_4_20mA:

                    break;

                default:

                    break;
                }

                break;
            }

            case CMD_SET_ENABLE:
            {
                /*
                    Aqui haverá a implementação de ativação e desativação de habilitado ou não do canal
                */

                uint8_t enable;

                switch (i2c_ctx->command_data[1])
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

                break;
            }

            default:
                break;
            }
            if (writeToMaster)
            {
                i2c_slave_write_buffer(I2C_SLAVE_NUM, tx_data, sizeof(tx_data), 10 / portTICK_PERIOD_MS);
                writeToMaster = false;
            }
        }
        vTaskDelay(pdMS_TO_TICKS(20));
    }

    vTaskDelete(NULL);
}
