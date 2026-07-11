#include "config.h"

/* ================= WIFI ================= */
const char* ssid     = "POLITEKNIK-NEGERI-MADURA";
const char* password = "";

/* ================= MQTT ================= */
const char* mqtt_server   = "mqtt.icminovasi.my.id";
const char* mqtt_user     = "poltera_water";
const char* mqtt_password = "P0lterajaya@2026";
const char* mqtt_clientid = "main_water_tank-8f14";
const char* mqtt_topic    = "poltera_water/main_water_tank-8f14/water_level";

/* ================= UART SENSOR ================= */
HardwareSerial sensorSerial(1);

/* ================= TIMERS ================= */
uint32_t      mqttTimer       = 0;
uint32_t      hbTimer         = 0;
uint32_t      configTimer     = 0;
unsigned long lastSensorMillis = 0;

/* ================= TELEGRAM ================= */
long          id_supAdm[ID_SUPADM_COUNT] = { 967791356, 689884161 };
unsigned long lastTgSend = 0;

/* ================= NETWORK OBJECTS ================= */
WiFiClient           espClient;
PubSubClient         client(espClient);
WiFiClientSecure     secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);

/* ================= SENSOR DATA ================= */
uint16_t distance_mm      = 0;
float    waterLevel_mm    = 0;
float    waterLevel_cm    = 0;
float    waterLevel_m     = 0;
float    lastWaterLevel_m = -999;

/* ================= TANK CONFIG ================= */
float EMPTY_LEVEL_M   = 0.15f;  // 15 cm
float WARNING_LEVEL_M = 0.40f;  // 40 cm
float HEIGHT_TANK_M   = 0.52f;  // 52 cm
float HEIGHT_TANK_MM  = 525.0f; // tinggi tandon
float WARNING_LEVEL_MM = 0;
float EMPTY_LEVEL_MM   = 0;

/* ================= STATE FLAGS ================= */
bool sensorOnline   = false;
bool blindActive    = false;
bool manualOverride = false;
