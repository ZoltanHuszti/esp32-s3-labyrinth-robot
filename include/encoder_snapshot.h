#pragma once
#include <stdint.h>

struct EncoderSnapshot
{
    int32_t leftCount;
    int32_t rightCount;
    uint32_t timestampMs;
};