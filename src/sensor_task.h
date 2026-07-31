#pragma once
#include <Arduino.h>
#include <DHT.h>
#include "config.h"

typedef struct
{
    float temperature;
    float humidity;
} SensorData_t;

extern QueueHandle_t xQueueSensorToMQTT;
extern QueueHandle_t xQueueSensorToLED;

DHT dht(PIN_DHT, DHT22);

void TaskSensorRead(void *pvParameters)
{
    dht.begin();

    while (1)
    {
        SensorData_t data;
        data.temperature = dht.readTemperature();
        data.humidity = dht.readHumidity();

        if (isnan(data.temperature) || isnan(data.humidity))
        {
            Serial.println("Gagal baca sensor DHT22");
        }
        else
        {
            xQueueSend(xQueueSensorToMQTT, &data, 100 / portTICK_PERIOD_MS);
            xQueueSend(xQueueSensorToLED, &data, 100 / portTICK_PERIOD_MS);

            Serial.print("Suhu: ");
            Serial.print(data.temperature);
            Serial.print(" C, Kelembapan: ");
            Serial.print(data.humidity);
            Serial.println(" %");
        }

        vTaskDelay(SENSOR_READ_INTERVAL_MS / portTICK_PERIOD_MS);
    }
}