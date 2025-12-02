#ifndef GLOBAL_H
#define GLOBAL_H

// Includes do sistema e periféricos
#include <stdio.h>
#include <stdint-gcc.h>
#include <stdint.h>
#include <esp_task_wdt.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "freertos/queue.h"
#include "freertos/event_groups.h"
#include "esp_system.h"
#include "esp_log.h"

// define para debug
#define TAG_DEBUG "DEBUG"

#include "../Tasks/tasks.h"

// Funções de inicialização:
#include "../init/init.h"

// Funções de aplicação:
#include "../includes/control_out.h"
#include "../includes/i2c_slave.h"
#include "../includes/hi_master.h"

// Structs:
#include "../structs/ST_OutChannels.h"
#include "../structs/ST_RequestReceive.h"

// Defines de uso do ledc:
#define LEDC_TIMER LEDC_TIMER_0
#define LEDC_MODE LEDC_LOW_SPEED_MODE
#define LEDC_OUTPUT_IO_1 (4)
#define LEDC_OUTPUT_IO_2 (5)
#define LEDC_OUTPUT_IO_3 (6)
#define LEDC_OUTPUT_IO_4 (7)
#define LEDC_CHANNEL_0 LEDC_CHANNEL_0
#define LEDC_CHANNEL_1 LEDC_CHANNEL_1
#define LEDC_CHANNEL_2 LEDC_CHANNEL_2
#define LEDC_CHANNEL_3 LEDC_CHANNEL_3
#define LEDC_DUTY_RES LEDC_TIMER_14_BIT
#define LEDC_FREQUENCY (1000)
#define NUM_OUTPUTS 4

#define PWM_MODE LEDC_MODE
#define PWM_TIMER LEDC_TIMER
#define PWM_RESOLUTION LEDC_DUTY_RES
#define PWM_FREQUENCY LEDC_FREQUENCY

// Definições de uso da i2c:
#define I2C_SLAVE_SCL_IO GPIO_NUM_18
#define I2C_SLAVE_SDA_IO GPIO_NUM_19
#define I2C_SLAVE_NUM 0
#define ANALOG_SLAVE_ADDR 0x01
#define SLAVE_LEN I2C_ADDR_BIT_LEN_7

#define MAX_QUANT_IN_ANALOG 16
#define MAX_QUANT_MODULO_IN_ANALOG 4
#define MAX_QUANT_IN_ANALOG_POR_MODULO 4

#define READ_COMMAND (0x30)
#define WRITE_COMMAND (0x20)
#define MASTER_FOUND (0x50)
#define ANALOG_IDENTIFIER (0x51)
#define CERTIFIED (0x60)

// Declaração de structs globais:
extern output_channel_t outputs[NUM_OUTPUTS];
extern i2c_context_slave *i2c_ctx;

#endif
