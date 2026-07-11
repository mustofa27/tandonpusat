#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <math.h>

/* ================= SOFTWARE ================= */
#define SOFTWARE_VERSION "TANDON_UART_MQTT_FINAL_V3"

/* ================= WIFI ================= */
extern const char* ssid;
extern const char* password;

/* ================= MQTT ================= */
extern const char* mqtt_server;
extern const char* mqtt_user;
extern const char* mqtt_password;
extern const char* mqtt_clientid;
extern const char* mqtt_topic;
#define MQTT_PORT 8883

/* ================= UART SENSOR ================= */
#define SENSOR_RX_PIN 16
#define SENSOR_TX_PIN 17
extern HardwareSerial sensorSerial;

/* ================= TANDON ================= */
#define CHANGE_THRESH     0.05f   // 5 cm
#define BLIND_DISTANCE_MM 250.0f  // 25 cm

/* ================= TIMING ================= */
#define MQTT_INTERVAL     1000   // ms
#define HB_INTERVAL        200   // ms
#define MSG_INTERVAL      3000   // ms
#define SENSOR_TIMEOUT    3000   // ms
#define CONFIG_INTERVAL  30000   // ms
#define TG_POLL_INTERVAL 10000   // ms

extern uint32_t      mqttTimer;
extern uint32_t      hbTimer;
extern uint32_t      configTimer;
extern unsigned long lastSensorMillis;

/* ================= TELEGRAM ================= */
#define BOT_TOKEN       ""
#define ID_SUPADM_COUNT 2
extern long          id_supAdm[ID_SUPADM_COUNT];
extern unsigned long lastTgSend;

/* ================= HARDWARE ================= */
#define ledInd 19

/* ================= NETWORK OBJECTS ================= */
extern WiFiClient           espClient;
extern PubSubClient         client;
extern WiFiClientSecure     secured_client;
extern UniversalTelegramBot bot;

/* ================= SENSOR DATA ================= */
extern uint16_t distance_mm;
extern float    waterLevel_mm;
extern float    waterLevel_cm;
extern float    waterLevel_m;
extern float    lastWaterLevel_m;

/* ================= TANK CONFIG ================= */
extern float EMPTY_LEVEL_M;
extern float WARNING_LEVEL_M;
extern float HEIGHT_TANK_M;
extern float HEIGHT_TANK_MM;
extern float WARNING_LEVEL_MM;
extern float EMPTY_LEVEL_MM;

/* ================= FEATURE FLAGS ================= */
#define ENABLE_SENSOR_SIM  true
#define ENABLE_SENSOR_UART false
#define ENABLE_MQTT        false

/* ================= STATE FLAGS ================= */
extern bool sensorOnline;
extern bool blindActive;
extern bool manualOverride;
