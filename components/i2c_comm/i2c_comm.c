#include "i2c_comm.h"
#include <string.h>
#include "driver/i2c_slave.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"

#define I2C_SLAVE_ADDR 0x10
#define I2C_RX_QUEUE_LEN 8
#define I2C_RX_TASK_STACK_SIZE 4096
#define I2C_RX_TASK_PRIORITY 10

static const char *TAG = "I2C_COMM";
static i2c_slave_dev_handle_t i2c_handle = NULL;
static QueueHandle_t i2c_rx_queue = NULL;
static volatile uint32_t i2c_rx_dropped = 0;

static bool i2c_on_receive(
    i2c_slave_dev_handle_t handle,
    const i2c_slave_rx_done_event_data_t *event,
    void *arg)
{
  (void)handle;
  QueueHandle_t queue = (QueueHandle_t)arg;
  i2c_rx_msg_t msg = {0};

  msg.len = event->length;
  if (msg.len > sizeof(msg.data))
  {
    msg.len = sizeof(msg.data);
  }

  memcpy(msg.data, event->buffer, msg.len);

  BaseType_t woken = pdFALSE;
  if (xQueueSendFromISR(queue, &msg, &woken) != pdTRUE)
  {
    i2c_rx_dropped++;
  }

  return woken == pdTRUE;
}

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

static void i2c_slave_task(void *arg)
{
  QueueHandle_t queue = (QueueHandle_t)arg;
  i2c_rx_msg_t msg;

  while (1)
  {
    if (xQueueReceive(queue, &msg, portMAX_DELAY) == pdTRUE)
    {
      esp_err_t ret = process_i2c_command(&msg);
      if (ret != ESP_OK)
      {
        ESP_LOGW(TAG, "Comando I2C rejeitado: %s", esp_err_to_name(ret));
      }

      if (i2c_rx_dropped > 0)
      {
        ESP_LOGW(TAG, "Mensagens I2C descartadas: %lu", (unsigned long)i2c_rx_dropped);
        i2c_rx_dropped = 0;
      }
    }
  }
}

esp_err_t i2c_comm_init(void)
{
  if (i2c_handle != NULL)
  {
    return ESP_OK;
  }

  i2c_rx_queue = xQueueCreate(I2C_RX_QUEUE_LEN, sizeof(i2c_rx_msg_t));
  if (i2c_rx_queue == NULL)
  {
    return ESP_ERR_NO_MEM;
  }

  i2c_slave_config_t config = {
      .i2c_port = 0,
      .sda_io_num = I2C_SDA_GPIO,
      .scl_io_num = I2C_SCL_GPIO,
      .clk_source = I2C_CLK_SRC_DEFAULT,
      .send_buf_depth = 128,
      .receive_buf_depth = 128,
      .slave_addr = I2C_SLAVE_ADDR,
      .addr_bit_len = I2C_ADDR_BIT_LEN_7,
  };

  esp_err_t ret = i2c_new_slave_device(&config, &i2c_handle);
  if (ret != ESP_OK)
  {
    vQueueDelete(i2c_rx_queue);
    i2c_rx_queue = NULL;
    return ret;
  }

  i2c_slave_event_callbacks_t callbacks = {
      .on_receive = i2c_on_receive,
  };

  ret = i2c_slave_register_event_callbacks(i2c_handle, &callbacks, i2c_rx_queue);
  if (ret != ESP_OK)
  {
    i2c_del_slave_device(i2c_handle);
    i2c_handle = NULL;
    vQueueDelete(i2c_rx_queue);
    i2c_rx_queue = NULL;
    return ret;
  }

  BaseType_t task_created = xTaskCreate(
      i2c_slave_task,
      "i2c_slave_task",
      I2C_RX_TASK_STACK_SIZE,
      i2c_rx_queue,
      I2C_RX_TASK_PRIORITY,
      NULL);

  if (task_created != pdPASS)
  {
    i2c_del_slave_device(i2c_handle);
    i2c_handle = NULL;
    vQueueDelete(i2c_rx_queue);
    i2c_rx_queue = NULL;
    return ESP_ERR_NO_MEM;
  }

  return ESP_OK;
}
