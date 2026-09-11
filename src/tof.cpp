#include "tof.h"
#include <Arduino.h>
#include <Wire.h>
#include <VL53L0X.h>

// Create a TwoWire instance for I2C communication with the 1. bus
static TwoWire I2C = TwoWire(0);

static VL53L0X rightToF;
static VL53L0X frontToF;

static bool rightOk = false;
static bool frontOk = false;

void tof_init(const ToF& tofConfig)
{
    rightOk = false;
    frontOk = false;

    I2C.begin(tofConfig.sdaPin, tofConfig.sclPin, 100000);

    rightToF.setBus(&I2C);
    frontToF.setBus(&I2C);

    rightToF.setTimeout(100);
    frontToF.setTimeout(100);

    pinMode(tofConfig.rightxshutPin, OUTPUT);
    pinMode(tofConfig.frontxshutPin, OUTPUT);
    digitalWrite(tofConfig.rightxshutPin, LOW);
    digitalWrite(tofConfig.frontxshutPin, LOW);
    
    delay(10);

    digitalWrite(tofConfig.rightxshutPin, HIGH);
    delay(10);

    if (!rightToF.init())
    {
        Serial.println("Failed to detect right VL53L0X");
        digitalWrite(tofConfig.rightxshutPin, LOW);
    }
    else
    {
        Serial.println("Right VL53L0X OK");
        rightOk = true;
        rightToF.setAddress(0x30); // Change the I2C address of the right sensor to avoid conflicts
    }

    digitalWrite(tofConfig.frontxshutPin, HIGH);
    delay(10);

    if (!frontToF.init())
    {
        Serial.println("Failed to detect front VL53L0X");
        digitalWrite(tofConfig.frontxshutPin, LOW);
    }
    else
    {
        Serial.println("Front VL53L0X OK");
        frontOk = true;
        frontToF.setAddress(0x31); // Change the I2C address of the front sensor to avoid conflicts
    }

    if(rightOk)
    {
        rightToF.startContinuous();
    }

    if(frontOk)
    {
        frontToF.startContinuous();
    }
}

uint16_t getRightDistance()
{
    if(!rightOk)
    {
        return 9999; // Return a large value to indicate that the sensor is not available
    }

    return rightToF.readRangeContinuousMillimeters();
}

uint16_t getFrontDistance()
{
    if(!frontOk)
    {
        return 9999; // Return a large value to indicate that the sensor is not available
    }

    return frontToF.readRangeContinuousMillimeters();
}

bool rightToFTimeout()
{
    return rightToF.timeoutOccurred();
}

bool frontToFTimeout()
{
    return frontToF.timeoutOccurred();
}