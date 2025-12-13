#include "../includes/convert_to_the_output.h"
#include "../structs/ST_OutChannels.h"

float normalized_out(float nOut, analog_range r)
{
    float normalized = 0;
    normalized = (nOut - r.min)  / (r.max - r.min);
    ESP_LOGI("DEBUG", "VALOR DO RANGE: MAX %f | MIN: %f | NORMALIZED: %f", r.max, r.min, normalized);
    return (float)normalized;
}
