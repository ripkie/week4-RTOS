#pragma once
#include <Arduino.h>
#include "config.h"
#include "sensor_task.h"

extern QueueHandle_t xQueueSensorToLED;
extern SemaphoreHandle_t xButtonSemaphore;

void TaskLEDControl(void *pvParameters)
{
    SensorData_t data;
    bool alertAcknowledged = false;

    while (1)
    {
        if (xSemaphoreTake(xButtonSemaphore, 0) == pdTRUE)
        {
            alertAcknowledged = true;
            Serial.println("Tombol ditekan, alert merah dimatikan sementara");
        }

        if (xQueueReceive(xQueueSensorToLED, &data, 500 / portTICK_PERIOD_MS) == pdTRUE)
        {
            bool overThreshold = data.temperature >= TEMP_THRESHOLD_C;

            if (overThreshold && !alertAcknowledged)
            {
                digitalWrite(PIN_LED_RED, HIGH);
                digitalWrite(PIN_LED_GREEN, LOW);
            }
            else
            {
                digitalWrite(PIN_LED_RED, LOW);
                digitalWrite(PIN_LED_GREEN, HIGH);

                if (!overThreshold)
                {
                    alertAcknowledged = false;
                }
            }
        }
    }
}