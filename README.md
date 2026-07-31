# Week 4 IoT - Real Time Operating System (RTOS)

## Deskripsi Proyek

Proyek ini merupakan tugas week 4 implementasi **Real Time Operating System (RTOS)** menggunakan **ESP32** dan **FreeRTOS**. Sistem terdiri dari beberapa task yang berjalan secara paralel untuk membaca data sensor DHT22, mengontrol LED, menangani interrupt dari push button, serta mengirim data melalui MQTT.

---

## Tujuan Pembelajaran

* Memahami konsep task management pada FreeRTOS.
* Menerapkan komunikasi antar-task menggunakan queue.
* Menerapkan sinkronisasi menggunakan binary semaphore.
* Mengimplementasikan interrupt service routine (ISR).
* Mengirim data sensor menggunakan MQTT.

---

## Komponen yang Digunakan

* ESP32 DevKit V1
* DHT22
* 2× LED Merah
* Push Button
* 2× Resistor 220 Ω

---

## Wiring

| Komponen    | Pin ESP32 |
| ----------- | --------- |
| DHT22 DATA  | GPIO 4    |
| LED 1       | GPIO 18   |
| LED 2       | GPIO 19   |
| Push Button | GPIO 27   |

---

## Struktur Folder

```text
project/

├── assets/
│   ├── simulasi-push-button.jpeg
│   ├── simulasi-suhu-normal.png
│   ├── simulasi-suhu-abnormal.png
│   └── diagram-wokwi.png
│
├── src/
│   ├── main.cpp
│   ├── sensor_task.h
│   ├── mqtt_task.h
│   ├── led_task.h
│   └── interrupt_handler.h
│
├── include/
├── lib/
├── diagram.json
├── wokwi.toml
├── platformio.ini
└── README.md
```

---

## Task yang Diimplementasikan

### 1. Sensor Task

Task ini bertugas membaca data suhu dan kelembapan dari sensor DHT22 secara periodik.

### 2. MQTT Task

Task ini bertugas menghubungkan ESP32 ke broker MQTT dan mengirim data sensor.

### 3. LED Task

Task ini bertugas mengontrol LED berdasarkan kondisi sistem.

### 4. Interrupt Handler

Push button menggunakan interrupt untuk mengirim sinyal ke task lain menggunakan binary semaphore.

---

## Inter-Task Communication

### Queue

Digunakan untuk mengirim data sensor dari Sensor Task ke MQTT Task.

### Binary Semaphore

Digunakan untuk sinkronisasi antara ISR dan LED Task.

---

## Konfigurasi Pin

```cpp
#define DHT_PIN      4
#define LED_1        18
#define LED_2        19
#define BUTTON_PIN   27
```

---

## Library yang Digunakan

* FreeRTOS
* WiFi
* PubSubClient
* DHT Sensor Library

---

# Diagram Rangkaian

![Diagram Rangkaian](./assets/diagram-wokwi.jpeg)

---

# Screenshot Simulasi

## Simulasi Push Button

![Simulasi Push Button](./assets/simulasi-push-button.jpeg)

---

## Simulasi Suhu Normal

![Simulasi Suhu Normal](./assets/simulasi-suhu-normal.png)

---

## Simulasi Suhu Abnormal

![Simulasi Suhu Abnormal](./assets/simulasi-suhu-abnormal.png)

---

## File Penting

* `diagram.json` → Konfigurasi rangkaian Wokwi.
* `wokwi.toml` → Konfigurasi simulator Wokwi.
* `platformio.ini` → Konfigurasi PlatformIO.
* `README.md` → Dokumentasi proyek.

---

## Anggota

* **Nama:** M Rifki Widya R
* **NIM:** 103012400186
* **Divisi:** Riset - IoT

