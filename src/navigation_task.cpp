#include "navigation_task.h"
#include "sensor_data.h"
#include "rtos_config.h"

#include <Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

void navigationTask(void *pvParameters)
{
    QueueHandle_t queue = static_cast<QueueHandle_t>(pvParameters);

    SensorData receivedData;    

    for (;;)
    {
        BaseType_t result = xQueueReceive(
            queue,
            &receivedData,
            pdMS_TO_TICKS(SENSOR_DATA_TIMEOUT_MS)
        );

        if (result != pdPASS)
        {           
            Serial.println("Sensor data timeout");
            continue;
        }

        if (!receivedData.frontValid || !receivedData.rightValid)
        {
            Serial.println("Invalid sensor measurement");
            continue;
        }

        if (millis() - receivedData.timestamp > SENSOR_DATA_TIMEOUT_MS)
        {
            Serial.println("Stale sensor data");
            continue;
        }

        Serial.print("Navigation received: ");
        Serial.println(receivedData.frontDistance);
    }
}