#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include "config.h"
#include "sensor_task.h"

extern QueueHandle_t xQueueSensorToMQTT;

WiFiClient espClient;
PubSubClient mqttClient(espClient);

void connectWiFi()
{
    Serial.print("Menghubungkan ke WiFi: ");
    Serial.println(WIFI_SSID);

    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED)
    {
        vTaskDelay(500 / portTICK_PERIOD_MS);
        Serial.print(".");
    }

    Serial.println("");
    Serial.print("WiFi tersambung, IP: ");
    Serial.println(WiFi.localIP());
}

void connectMQTT()
{
    mqttClient.setServer(MQTT_BROKER, MQTT_PORT);

    while (!mqttClient.connected())
    {
        Serial.println("Menghubungkan ke broker MQTT...");

        if (mqttClient.connect(MQTT_CLIENT_ID))
        {
            Serial.println("Berhasil tersambung ke broker MQTT");
        }
        else
        {
            Serial.print("Gagal konek, kode: ");
            Serial.println(mqttClient.state());
            vTaskDelay(2000 / portTICK_PERIOD_MS);
        }
    }
}

void TaskMQTTPublish(void *pvParameters)
{
    connectWiFi();
    connectMQTT();

    SensorData_t data;
    char payload[64];

    while (1)
    {
        if (WiFi.status() != WL_CONNECTED)
        {
            connectWiFi();
        }

        if (!mqttClient.connected())
        {
            connectMQTT();
        }

        mqttClient.loop();

        if (xQueueReceive(xQueueSensorToMQTT, &data, 1000 / portTICK_PERIOD_MS) == pdTRUE)
        {
            sprintf(payload, "{\"temperature\":%.1f,\"humidity\":%.1f}", data.temperature, data.humidity);
            mqttClient.publish(MQTT_TOPIC, payload);

            Serial.print("Data terkirim ke MQTT: ");
            Serial.println(payload);
        }
    }
}