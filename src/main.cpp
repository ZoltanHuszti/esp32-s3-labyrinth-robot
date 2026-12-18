#include <Arduino.h>
#include <Wire.h>
#include <freertos/queue.h>

#include "encoder.h"
#include "motor.h"
#include "controller.h"
#include "test_profile.h"
#include "tof.h"
#include "pins.h"
#include "tof_task.h"
#include "navigation_task.h"
#include "tof_data.h"
#include "motor_command.h"
#include "encoder_snapshot.h"
#include "motor_control_task.h"

void setup()
{
    
    Serial.begin(115200);
    delay(2000);

    encoders_init(LEFT_ENC_A_PIN, LEFT_ENC_B_PIN, RIGHT_ENC_A_PIN, RIGHT_ENC_B_PIN);
    motors_init(LEFT_MOTOR_IN1_PIN, LEFT_MOTOR_IN2_PIN, RIGHT_MOTOR_IN3_PIN, RIGHT_MOTOR_IN4_PIN);
    controllers_init();
    
    ToF tofConfig = {
        .rightxshutPin = RIGHT_TOF_XSHUT,
        .frontxshutPin = FRONT_TOF_XSHUT,
        .sdaPin = I2C_SDA_PIN,
        .sclPin = I2C_SCL_PIN
    };

    tof_init(tofConfig);

    QueueHandle_t tofQueue = xQueueCreate(1, sizeof(ToFData));

    QueueHandle_t motorCommandQueue = xQueueCreate(1, sizeof(MotorCommand));

    QueueHandle_t encoderSnapshotQueue = xQueueCreate(1, sizeof(EncoderSnapshot));

    if (tofQueue == nullptr)
    {
        Serial.println("Failed to create sensor queue");
        return;
    }

    if (motorCommandQueue == nullptr)
    {
        Serial.println("Failed to create motorCommand Queue");
        return;
    }

    if (encoderSnapshotQueue == nullptr)
    {
        Serial.println("Failed to create encoderSnapshot Queue");
        return;
    }

    static MotorControlTaskParams motorParams;

    motorParams.motorCommandQueue = motorCommandQueue;
    motorParams.encoderSnapshotQueue = encoderSnapshotQueue;

    static NavigationTaskParams navParams;

    navParams.tofQueue = tofQueue;
    navParams.encoderSnapshotQueue = encoderSnapshotQueue;
    navParams.motorCommandQueue = motorCommandQueue;

    BaseType_t ToFTask = xTaskCreate(
        tofTask,
        "ToFTask",
        4096,
        tofQueue,
        1,
        nullptr
    );

    BaseType_t NavigationTask = xTaskCreate(
        navigationTask,
        "NavigationTask",
        4096,
        &navParams,
        1,
        nullptr
    );

    BaseType_t MotorTask = xTaskCreate(
        motorControlTask,
        "MotorControlTask",
        4096,
        &motorParams,
        2,
        nullptr
    );

    if (ToFTask != pdPASS)
    {
        Serial.println("ERROR: ToFTask creation failed");
    }

    if (NavigationTask != pdPASS)
    {
        Serial.println("ERROR: NavigationTask creation failed");
    }

    if (MotorTask != pdPASS)
    {
        Serial.println("ERROR: MotorControlTask creation failed");
        motorsStop();
    }

    if (ToFTask == pdPASS &&
        NavigationTask == pdPASS &&
        MotorTask == pdPASS)
    {
        Serial.println("ESP32-S3 Labyrinth Robot - FreeRTOS initialized");
    }
    else
    {
        Serial.println("ERROR: FreeRTOS task initialization incomplete");
        motorsStop();
    }
}

void loop()
{
    vTaskDelay(pdMS_TO_TICKS(1000));
}