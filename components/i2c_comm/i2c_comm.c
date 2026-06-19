#include "i2c_comm.h"

#include <string.h>

#include "driver/i2c.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define I2C_SLAVE_PORT I2C_NUM_0
#define I2C_SLAVE_ADDR 0x10
#define I2C_SLAVE_RX_BUFFER_SIZE 128
#define I2C_SLAVE_TX_BUFFER_SIZE 128
#define I2C_SLAVE_MAX_SPEED_HZ 400000
#define I2C_RX_TASK_STACK_SIZE 4096
#define I2C_RX_TASK_PRIORITY 10
#define I2C_PAYLOAD_TIMEOUT_MS 100

static const char *TAG = "I2C_COMM";
static bool i2c_initialized = false;

static esp_err_t process_i2c_command(const i2c_rx_msg_t *msg)
{
  if (msg == NULL || msg->len < 2)
  {
    return ESP_ERR_INVALID_ARG;
  }

  uint8_t cmd = msg->data[0];
  uint8_t channel = msg->data[1];

  switch (cmd)
  {
  case I2C_CMD_SET_VALUE:
  {
    if (msg->len != 6)
    {
      return ESP_ERR_INVALID_SIZE;
    }

    uint32_t duty =
        ((uint32_t)msg->data[2]) |
        ((uint32_t)msg->data[3] << 8) |
        ((uint32_t)msg->data[4] << 16) |
        ((uint32_t)msg->data[5] << 24);

    return analog_output_set_value(channel, duty);
  }

  case I2C_CMD_SET_ENABLE:
    if (msg->len != 3)
    {
      return ESP_ERR_INVALID_SIZE;
    }

    return analog_output_set_enable(channel, msg->data[2] != 0);

  default:
    return ESP_ERR_NOT_SUPPORTED;
  }
}

static size_t command_payload_size(uint8_t command)
{
  switch (command)
  {
  case I2C_CMD_SET_VALUE:
    return 5;
  case I2C_CMD_SET_ENABLE:
    return 2;
  default:
    return 0;
  }
}

static void i2c_slave_task(void *arg)
{
  (void)arg;

  while (1)
  {
    i2c_rx_msg_t msg = {0};
    int received = i2c_slave_read_buffer(
        I2C_SLAVE_PORT,
        &msg.data[0],
        1,
        portMAX_DELAY);

    if (received != 1)
    {
      continue;
    }

    size_t payload_size = command_payload_size(msg.data[0]);
    if (payload_size == 0)
    {
      ESP_LOGW(TAG, "Comando I2C desconhecido: 0x%02X", msg.data[0]);
      continue;
    }

    received = i2c_slave_read_buffer(
        I2C_SLAVE_PORT,
        &msg.data[1],
        payload_size,
        pdMS_TO_TICKS(I2C_PAYLOAD_TIMEOUT_MS));

    if (received != (int)payload_size)
    {
      ESP_LOGW(TAG, "Pacote I2C incompleto cmd=0x%02X recebido=%d esperado=%u",
               msg.data[0], received, (unsigned)payload_size);
      continue;
    }

    msg.len = payload_size + 1;
    esp_err_t ret = process_i2c_command(&msg);
    if (ret != ESP_OK)
    {
      ESP_LOGW(TAG, "Comando I2C rejeitado cmd=0x%02X canal=%u: %s",
               msg.data[0], msg.data[1], esp_err_to_name(ret));
    }
  }
}

esp_err_t i2c_comm_init(void)
{
  if (i2c_initialized)
  {
    return ESP_OK;
  }

  i2c_config_t config = {
      .mode = I2C_MODE_SLAVE,
      .sda_io_num = I2C_SDA_GPIO,
      .scl_io_num = I2C_SCL_GPIO,
      .sda_pullup_en = GPIO_PULLUP_ENABLE,
      .scl_pullup_en = GPIO_PULLUP_ENABLE,
      .slave = {
          .addr_10bit_en = 0,
          .slave_addr = I2C_SLAVE_ADDR,
          .maximum_speed = I2C_SLAVE_MAX_SPEED_HZ,
      },
      .clk_flags = 0,
  };

  esp_err_t ret = i2c_param_config(I2C_SLAVE_PORT, &config);
  if (ret != ESP_OK)
  {
    return ret;
  }

  ret = i2c_driver_install(
      I2C_SLAVE_PORT,
      I2C_MODE_SLAVE,
      I2C_SLAVE_RX_BUFFER_SIZE,
      I2C_SLAVE_TX_BUFFER_SIZE,
      0);
  if (ret != ESP_OK)
  {
    return ret;
  }

  if (xTaskCreate(
          i2c_slave_task,
          "i2c_slave_task",
          I2C_RX_TASK_STACK_SIZE,
          NULL,
          I2C_RX_TASK_PRIORITY,
          NULL) != pdPASS)
  {
    i2c_driver_delete(I2C_SLAVE_PORT);
    return ESP_ERR_NO_MEM;
  }

  i2c_initialized = true;
  ESP_LOGI(TAG, "I2C slave iniciado addr=0x%02X SDA=%d SCL=%d",
           I2C_SLAVE_ADDR, I2C_SDA_GPIO, I2C_SCL_GPIO);
  return ESP_OK;
}
