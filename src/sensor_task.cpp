#include "sensor_task.h"
#include "sensor_data.h"
#include "rtos_config.h"
#include "tof.h"

#include <Arduino.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>

void sensorTask(void *pvParameters)
{
    QueueHandle_t queue = static_cast<QueueHandle_t>(pvParameters);

    const TickType_t period = pdMS_TO_TICKS(SENSOR_TASK_PERIOD_MS);
    TickType_t lastWakeTime = xTaskGetTickCount();

    for (;;)
    {
        // TODO: Implement non-blocking ToF acquisition .
        // Sequential sensor timeouts may exceed the task period.
        // Track measurement freshness per sensor.

        // TODO: Implement per-sensor validity and freshness tracking.
        // Currently, SensorData uses a shared timestamp for all measurements.
        // With five ToF sensors, each measurement should have its own
        // validity status and timestamp to detect stale or failed readings.

        SensorData data;

        data.frontDistance = getFrontDistance();
        data.rightDistance = getRightDistance();

        data.frontValid = !frontToFTimeout() && (data.frontDistance != 9999);
        data.rightValid = !rightToFTimeout() && (data.rightDistance != 9999);

        data.timestamp = millis();

        xQueueOverwrite(queue, &data);

        vTaskDelayUntil(&lastWakeTime, period);
    }
}