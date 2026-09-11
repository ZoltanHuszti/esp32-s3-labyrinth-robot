#ifndef TOF_H
#define TOF_H

#include <Arduino.h>

struct ToF
{
    uint8_t rightxshutPin;
    uint8_t frontxshutPin;
    uint8_t sdaPin;
    uint8_t sclPin;
};

void tof_init(const ToF& tofConfig);

uint16_t getRightDistance();
uint16_t getFrontDistance();

bool rightToFTimeout();
bool frontToFTimeout();

#endif