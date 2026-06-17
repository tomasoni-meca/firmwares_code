#include "analog_out.h"

static int32_t voltage_range_raw_offsets[NUM_OUTPUTS][ANALOG_OUTPUT_VOLTAGE_RANGE_COUNT] = {
    [0] = {
        [ANALOG_OUTPUT_VOLTAGE_RANGE_0_10V] = 0,
        [ANALOG_OUTPUT_VOLTAGE_RANGE_2_10V] = 0,
    },
    [1] = {
        [ANALOG_OUTPUT_VOLTAGE_RANGE_0_10V] = 0,
        [ANALOG_OUTPUT_VOLTAGE_RANGE_2_10V] = 0,
    },
    [2] = {
        [ANALOG_OUTPUT_VOLTAGE_RANGE_0_10V] = 0,
        [ANALOG_OUTPUT_VOLTAGE_RANGE_2_10V] = 0,
    },
    [3] = {
        [ANALOG_OUTPUT_VOLTAGE_RANGE_0_10V] = 0,
        [ANALOG_OUTPUT_VOLTAGE_RANGE_2_10V] = 0,
    },
};

static int32_t current_range_raw_offsets[NUM_OUTPUTS][ANALOG_OUTPUT_CURRENT_RANGE_COUNT] = {
    [0] = {
        [ANALOG_OUTPUT_CURRENT_RANGE_0_20MA] = 0,
        [ANALOG_OUTPUT_CURRENT_RANGE_4_20MA] = 0,
    },
    [1] = {
        [ANALOG_OUTPUT_CURRENT_RANGE_0_20MA] = 0,
        [ANALOG_OUTPUT_CURRENT_RANGE_4_20MA] = 0,
    },
    [2] = {
        [ANALOG_OUTPUT_CURRENT_RANGE_0_20MA] = 0,
        [ANALOG_OUTPUT_CURRENT_RANGE_4_20MA] = 0,
    },
    [3] = {
        [ANALOG_OUTPUT_CURRENT_RANGE_0_20MA] = 0,
        [ANALOG_OUTPUT_CURRENT_RANGE_4_20MA] = 0,
    },
};

static bool analog_output_channel_is_valid(int channel)
{
  return channel >= 0 && channel < NUM_OUTPUTS;
}

static bool analog_output_type_is_valid(analog_output_type_t type)
{
  return type >= 0 && type < ANALOG_OUTPUT_TYPE_COUNT;
}

static bool analog_output_voltage_range_is_valid(analog_output_voltage_range_t range)
{
  return range >= 0 && range < ANALOG_OUTPUT_VOLTAGE_RANGE_COUNT;
}

static bool analog_output_current_range_is_valid(analog_output_current_range_t range)
{
  return range >= 0 && range < ANALOG_OUTPUT_CURRENT_RANGE_COUNT;
}

static uint32_t clamp_duty(uint32_t duty)
{
  return duty > LEDC_DUTY_MAX ? LEDC_DUTY_MAX : duty;
}

static uint32_t apply_mode_offset(int channel, uint32_t duty)
{
  int32_t offset = 0;

  if (outputs[channel].active_type == ANALOG_OUTPUT_TYPE_VOUT)
  {
    offset = voltage_range_raw_offsets[channel][outputs[channel].voltage_range];
  }
  else
  {
    offset = current_range_raw_offsets[channel][outputs[channel].current_range];
  }

  int32_t adjusted_duty = (int32_t)clamp_duty(duty) +
                          offset;

  if (adjusted_duty < 0)
  {
    return 0;
  }

  if ((uint32_t)adjusted_duty > LEDC_DUTY_MAX)
  {
    return LEDC_DUTY_MAX;
  }

  return (uint32_t)adjusted_duty;
}

static esp_err_t analog_output_apply_duty(int channel, uint32_t duty)
{
  outputs[channel].duty = clamp_duty(duty);
  outputs[channel].applied_duty = apply_mode_offset(channel, outputs[channel].duty);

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
    outputs[channel].enable = 1;
    esp_err_t ret = analog_output_apply_duty(channel, LEDC_DUTY);
    if (ret != ESP_OK)
    {
      return ret;
    }
  }

  return ESP_OK;
}

esp_err_t analog_output_set_mode(int channel, analog_output_type_t type, uint8_t range)
{
  if (!analog_output_channel_is_valid(channel) || !analog_output_type_is_valid(type))
  {
    return ESP_ERR_INVALID_ARG;
  }

  if (type == ANALOG_OUTPUT_TYPE_VOUT)
  {
    analog_output_voltage_range_t voltage_range = (analog_output_voltage_range_t)range;
    if (!analog_output_voltage_range_is_valid(voltage_range))
    {
      return ESP_ERR_INVALID_ARG;
    }

    outputs[channel].voltage_range = voltage_range;
  }
  else
  {
    analog_output_current_range_t current_range = (analog_output_current_range_t)range;
    if (!analog_output_current_range_is_valid(current_range))
    {
      return ESP_ERR_INVALID_ARG;
    }

    outputs[channel].current_range = current_range;
  }

  outputs[channel].active_type = type;

  if (!outputs[channel].enable)
  {
    return ESP_OK;
  }

  return analog_output_apply_duty(channel, outputs[channel].duty);
}

esp_err_t analog_output_set_raw_offset(int channel, analog_output_type_t type, uint8_t range, int32_t offset)
{
  if (!analog_output_channel_is_valid(channel) || !analog_output_type_is_valid(type))
  {
    return ESP_ERR_INVALID_ARG;
  }

  if (type == ANALOG_OUTPUT_TYPE_VOUT)
  {
    analog_output_voltage_range_t voltage_range = (analog_output_voltage_range_t)range;
    if (!analog_output_voltage_range_is_valid(voltage_range))
    {
      return ESP_ERR_INVALID_ARG;
    }

    voltage_range_raw_offsets[channel][voltage_range] = offset;
  }
  else
  {
    analog_output_current_range_t current_range = (analog_output_current_range_t)range;
    if (!analog_output_current_range_is_valid(current_range))
    {
      return ESP_ERR_INVALID_ARG;
    }

    current_range_raw_offsets[channel][current_range] = offset;
  }

  if (!outputs[channel].enable || outputs[channel].active_type != type)
  {
    return ESP_OK;
  }

  if (type == ANALOG_OUTPUT_TYPE_VOUT && outputs[channel].voltage_range != range)
  {
    return ESP_OK;
  }

  if (type == ANALOG_OUTPUT_TYPE_IOUT && outputs[channel].current_range != range)
  {
    return ESP_OK;
  }

  return analog_output_apply_duty(channel, outputs[channel].duty);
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
    outputs[channel].applied_duty = LEDC_DUTY;
    esp_err_t ret = ledc_set_duty(LEDC_SPEED_MODE, outputs[channel].channel, LEDC_DUTY);
    if (ret != ESP_OK)
    {
      return ret;
    }

    return ledc_update_duty(LEDC_SPEED_MODE, outputs[channel].channel);
  }

  return analog_output_apply_duty(channel, outputs[channel].duty);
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
