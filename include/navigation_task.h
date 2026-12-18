#pragma once

#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>

struct NavigationTaskParams
{
    QueueHandle_t tofQueue;
    QueueHandle_t encoderSnapshotQueue;
    QueueHandle_t motorCommandQueue;
};

void navigationTask(void *pvParameters);