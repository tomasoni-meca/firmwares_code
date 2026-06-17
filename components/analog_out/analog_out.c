#include "analog_out.h"

static bool analog_output_channel_is_valid(int channel)
{
  return channel >= 0 && channel < NUM_OUTPUTS;
}

static uint32_t clamp_duty(uint32_t duty)
{
  return duty > LEDC_DUTY_MAX ? LEDC_DUTY_MAX : duty;
}

static esp_err_t analog_output_apply_duty(int channel, uint32_t duty)
{
  outputs[channel].duty = clamp_duty(duty);
  outputs[channel].applied_duty = outputs[channel].duty;

  esp_err_t ret = ledc_set_duty(LEDC_SPEED_MODE, outputs[channel].channel, outputs[channel].applied_duty);
  if (ret != ESP_OK)
  {
    return ret;
  }

  return ledc_update_duty(LEDC_SPEED_MODE, outputs[channel].channel);
}

esp_err_t analog_outputs_init(void)
{
  ledc_init();

  for (int channel = 0; channel < NUM_OUTPUTS; channel++)
  {
    outputs[channel].enable = 0;
    esp_err_t ret = analog_output_apply_duty(channel, LEDC_DUTY);
    if (ret != ESP_OK)
    {
      return ret;
    }
  }

  return ESP_OK;
}

esp_err_t analog_output_set_enable(int channel, bool enable)
{
  if (!analog_output_channel_is_valid(channel))
  {
    return ESP_ERR_INVALID_ARG;
  }

  outputs[channel].enable = enable ? 1 : 0;

  if (!enable)
  {
    outputs[channel].duty = LEDC_DUTY;
    outputs[channel].applied_duty = LEDC_DUTY;
    esp_err_t ret = ledc_set_duty(LEDC_SPEED_MODE, outputs[channel].channel, LEDC_DUTY);
    if (ret != ESP_OK)
    {
      return ret;
    }

    ret = ledc_update_duty(LEDC_SPEED_MODE, outputs[channel].channel);
    if (ret != ESP_OK)
    {
      return ret;
    }

    return set_channel_led(channel, false);
  }

  return set_channel_led(channel, true);
}

int analog_output_get_enable(int channel)
{
  if (!analog_output_channel_is_valid(channel))
  {
    return ESP_ERR_INVALID_ARG;
  }

  return outputs[channel].enable;
}

esp_err_t analog_output_set_value(int channel, uint32_t duty)
{
  if (!analog_output_channel_is_valid(channel))
  {
    return ESP_ERR_INVALID_ARG;
  }

  if (!outputs[channel].enable)
  {
    return ESP_ERR_INVALID_STATE;
  }

  return analog_output_apply_duty(channel, duty);
}
