#pragma once

#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

struct MotorControlTaskParams
{
    QueueHandle_t motorCommandQueue;
    QueueHandle_t encoderSnapshotQueue;
};

void motorControlTask(void *pvParameters);