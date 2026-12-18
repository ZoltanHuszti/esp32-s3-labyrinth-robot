#pragma once
#include <stdint.h>

struct MotorCommand
{
    float leftTargetSpeed;
    float rightTargetSpeed;
    uint32_t timestampMs;
};