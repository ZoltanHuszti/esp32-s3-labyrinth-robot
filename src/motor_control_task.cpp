
#include "motor_control_task.h"
#include "rtos_config.h"
#include "encoder.h"
#include "encoder_snapshot.h"
#include "motor_command.h"
#include "controller.h"
#include "motor.h"

#include <Arduino.h>
#include <freertos/task.h>
#include <freertos/queue.h>

void motorControlTask(void *pvParameters)
{
    MotorControlTaskParams *params =
        static_cast<MotorControlTaskParams*>(pvParameters);

    QueueHandle_t motorCommandQueue = params->motorCommandQueue;
    QueueHandle_t encoderSnapshotQueue = params->encoderSnapshotQueue;

    const TickType_t period = pdMS_TO_TICKS(MOTOR_CONTROL_TASK_PERIOD_MS);
    TickType_t lastWakeTime = xTaskGetTickCount();

    MotorCommand currentCommand{};
    bool hasCommand = false;

    uint32_t previousTimeUs = micros();

    // Wait for the first control period
    vTaskDelayUntil(&lastWakeTime, period);

    for (;;)
    {
        uint32_t nowUs = micros();
        float dt = (nowUs - previousTimeUs) / 1000000.0f;
        previousTimeUs = nowUs;

        // 1. Read encoder counters
        EncoderSnapshot snapshot{};

        snapshot.leftCount = getLeftEncoderCount();
        snapshot.rightCount = getRightEncoderCount();
        snapshot.timestampMs = millis();

        // 2. Publish the latest encoder snapshot
        xQueueOverwrite(encoderSnapshotQueue, &snapshot);

        // 3. Receive the latest motor command (non-blocking)
        if (xQueueReceive(motorCommandQueue, &currentCommand, 0) == pdPASS)
        {
            hasCommand = true;
        }

        // 4. Check command freshness
        bool commandValid =
            hasCommand &&
            (millis() - currentCommand.timestampMs <= MOTOR_COMMAND_TIMEOUT_MS);

        // 5. Determine target speeds
        float leftTargetSpeed =
            commandValid ? currentCommand.leftTargetSpeed : 0.0f;

        float rightTargetSpeed =
            commandValid ? currentCommand.rightTargetSpeed : 0.0f;

        // Calculate measured wheel speeds [counts/s]
        float leftMeasuredSpeed = leftMotorSpeed(dt);
        float rightMeasuredSpeed = rightMotorSpeed(dt);

        bool stopRequested =
            !commandValid ||
            (leftTargetSpeed == 0.0f && rightTargetSpeed == 0.0f);

        if (stopRequested)
        {
            motorsStop();
            controllers_reset();
        }
        else
        {
            // Calculate speed errors
            float leftError = calcError(leftTargetSpeed, leftMeasuredSpeed);
            float rightError = calcError(rightTargetSpeed, rightMeasuredSpeed);

            // Update PI controllers
            int leftPWM = leftPI_update(leftError, dt);
            int rightPWM = rightPI_update(rightError, dt);

            // Apply motor outputs
            leftMotorSet(leftPWM);
            rightMotorSet(rightPWM);
        }

        vTaskDelayUntil(&lastWakeTime, period);
    }
}
