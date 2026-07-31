#include <Arduino.h>
#include "config.h"
#include "sensor_task.h"
#include "mqtt_task.h"
#include "led_task.h"

QueueHandle_t xQueueSensorToMQTT;
QueueHandle_t xQueueSensorToLED;
SemaphoreHandle_t xButtonSemaphore;

void IRAM_ATTR buttonISR()
{
  BaseType_t xHigherPriorityTaskWoken = pdFALSE;
  xSemaphoreGiveFromISR(xButtonSemaphore, &xHigherPriorityTaskWoken);
  portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}

void setup()
{
  Serial.begin(115200);
  delay(200);

  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_BUTTON, INPUT_PULLUP);

  xQueueSensorToMQTT = xQueueCreate(5, sizeof(SensorData_t));
  xQueueSensorToLED = xQueueCreate(5, sizeof(SensorData_t));
  xButtonSemaphore = xSemaphoreCreateBinary();

  attachInterrupt(digitalPinToInterrupt(PIN_BUTTON), buttonISR, FALLING);

  xTaskCreatePinnedToCore(TaskSensorRead, "SensorTask", 4096, NULL, 2, NULL, 1);
  xTaskCreatePinnedToCore(TaskMQTTPublish, "MQTTTask", 8192, NULL, 1, NULL, 0);
  xTaskCreatePinnedToCore(TaskLEDControl, "LEDTask", 2048, NULL, 1, NULL, 1);

  Serial.println("Semua task berhasil dibuat");

  vTaskDelete(NULL);
}

void loop()
{
}