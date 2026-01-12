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
#include "../includes/read_and_write_slave.h"
#include "../includes/duty.h"
#include "../includes/convert_to_the_output.h"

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
#define LEDC_DUTY_RES LEDC_TIMER_13_BIT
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
#define ANALOG_SLAVE_ADDR 0x10
#define SLAVE_LEN I2C_ADDR_BIT_LEN_7

#define MAX_QUANT_IN_ANALOG 16
#define MAX_QUANT_MODULO_IN_ANALOG 4
#define MAX_QUANT_IN_ANALOG_POR_MODULO 4

#define MASTER_FOUND (0x60)
#define CERTIFIED (0x61)
#define ANALOG_IDENTIFIER (0x62)

#define MODE_0_20mA (0x10)
#define MODE_4_20mA (0x20)
#define MODE_0_10V (0x30)
#define MODE_2_10V (0x40)
#define MODE_MINUS_10_10V (0x50)
#define ENABLE_OFF (0x60)
#define ENABLE_ON (0x60)

#define MAX_DUTY 8191;

extern analog_range MAX_0_20mA;
extern analog_range MAX_4_20mA;
extern analog_range MAX_0_10V;
extern analog_range MAX_2_10V;
extern analog_range MAX_2_10V;
extern analog_range MAX_MINUS_10_10V;

// Declaração de structs globais:
extern output_channel_t outputs[NUM_OUTPUTS];
extern i2c_context_slave *i2c_ctx;
extern slave_mode_execution_t action_slave;

#endif
