#pragma once
#include <stdint.h>

struct SensorData
{
    uint16_t frontDistance;
    uint16_t rightDistance;

    bool frontValid;
    bool rightValid;
    
    uint32_t timestamp;
};