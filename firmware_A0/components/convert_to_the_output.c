#include "../includes/convert_to_the_output.h"
#include "../structs/ST_OutChannels.h"

uint32_t normalized_out(float nOut, analog_range r)
{
    uint32_t normalized;
    normalized = (nOut - r.min)  / (r.max - r.min);
    return normalized;
}
