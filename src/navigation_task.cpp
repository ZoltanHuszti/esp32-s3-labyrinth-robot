
#include "navigation_task.h"
#include "tof_data.h"
#include "encoder_snapshot.h"
#include "motor_command.h"
#include "rtos_config.h"

#include <Arduino.h>
#include <freertos/task.h>
#include <freertos/queue.h>

void navigationTask(void *pvParameters)
{
    NavigationTaskParams *params = static_cast<NavigationTaskParams*>(pvParameters);

    ToFData tofData{};
    EncoderSnapshot encoderData{};

    for (;;)
    {
        // 1. Wait for new ToF data
        BaseType_t result = xQueueReceive(
            params->tofQueue,
            &tofData,
            pdMS_TO_TICKS(TOF_DATA_TIMEOUT_MS)
        );

        // Default command: stop
        MotorCommand command{};
        command.leftTargetSpeed = 0.0f;
        command.rightTargetSpeed = 0.0f;

        if (result != pdPASS)
        {
            Serial.println("ToF data timeout");
        }
        else if (!tofData.frontValid || !tofData.rightValid)
        {
            Serial.println("Invalid ToF measurement");
        }
        else if (millis() - tofData.timestamp > TOF_DATA_TIMEOUT_MS)
        {
            Serial.println("Stale ToF data");
        }
        else
        {
            // 2. Read the latest encoder snapshot
            BaseType_t encoderResult = xQueuePeek(
                params->encoderSnapshotQueue,
                &encoderData,
                0
            );

            if (encoderResult == pdPASS)
            {
                // TODO: Check encoder snapshot freshness
                // TODO: Calculate robot odometry
                // TODO: Calculate navigation target speeds

                Serial.print("Encoder L: ");
                Serial.print(encoderData.leftCount);
                Serial.print(" | R: ");
                Serial.println(encoderData.rightCount);
            }
        }

        // 3. Publish motor command
        command.timestampMs = millis();

        xQueueOverwrite(
            params->motorCommandQueue,
            &command
        );
    }
}
