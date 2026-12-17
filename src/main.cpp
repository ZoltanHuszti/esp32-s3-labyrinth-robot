#include <Arduino.h>
#include <Wire.h>
#include <freertos/queue.h>

#include "encoder.h"
#include "motor.h"
#include "controller.h"
#include "test_profile.h"
#include "tof.h"
#include "pins.h"
#include "sensor_task.h"
#include "navigation_task.h"
#include "sensor_data.h"

#define SAMPLING_TIME_MS 25

void setup()
{
    
    Serial.begin(115200);
    delay(2000);

    // encoders_init(LEFT_ENC_A_PIN, LEFT_ENC_B_PIN, RIGHT_ENC_A_PIN, RIGHT_ENC_B_PIN);
    // motors_init(LEFT_MOTOR_IN1_PIN, LEFT_MOTOR_IN2_PIN, RIGHT_MOTOR_IN3_PIN, RIGHT_MOTOR_IN4_PIN);
    // controllers_init();
    
    ToF tofConfig = {
        .rightxshutPin = RIGHT_TOF_XSHUT,
        .frontxshutPin = FRONT_TOF_XSHUT,
        .sdaPin = I2C_SDA_PIN,
        .sclPin = I2C_SCL_PIN
    };

    tof_init(tofConfig);

    QueueHandle_t sensorQueue = xQueueCreate(1, sizeof(SensorData));

    if (sensorQueue == nullptr)
    {
        Serial.println("Failed to create sensor queue");
        return;
    }

    BaseType_t sensTaskRes = xTaskCreate(
        sensorTask,
        "SensorTask",
        4096,
        sensorQueue,
        1,
        nullptr
    );

    BaseType_t NaviTaskRes = xTaskCreate(
        navigationTask,
        "NavigationTask",
        4096,
        sensorQueue,
        1,
        nullptr
    );

    if (sensTaskRes != pdPASS)
    {
        Serial.println("ERROR: SensorTask creation failed");
    }

    if (NaviTaskRes != pdPASS)
    {
        Serial.println("ERROR: NavigationTask creation failed");
    }

    Serial.println("ESP32-S3 Labyrinth Robot - ToF test");
    delay(2000);
}

void loop()
{
    vTaskDelay(pdMS_TO_TICKS(1000));
}