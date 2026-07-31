#pragma once

#define WIFI_SSID "Wokwi-GUEST"
#define WIFI_PASSWORD ""

#define MQTT_BROKER "test.mosquitto.org"
#define MQTT_PORT 1883
#define MQTT_CLIENT_ID "esp32_week4_rtos"
#define MQTT_TOPIC "cps/week4/sensor"

#define PIN_DHT 4
#define PIN_LED_GREEN 19
#define PIN_LED_RED 18
#define PIN_BUTTON 27

#define SENSOR_READ_INTERVAL_MS 2000
#define TEMP_THRESHOLD_C 30.0