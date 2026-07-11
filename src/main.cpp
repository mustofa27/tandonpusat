/* ======================================================
        PROGRAM TANDON OTOMATIS DENGAN MONITORING
  MQTT PUBLISH + HTTPS GET CONFIG (SERVER KAMPUS)
              GEDUNG A
====================================================== */
#include "config.h"
#include "sensor.h"
#include "wifi_mqtt.h"
#include "telegram.h"

/* ================= SETUP ================= */
void setup() {
  Serial.begin(115200);
  Serial.println();
  Serial.println(SOFTWARE_VERSION);
  pinMode(ledInd, OUTPUT);
  digitalWrite(ledInd, HIGH);
  sensorSerial.begin(9600, SERIAL_8N1, SENSOR_RX_PIN, SENSOR_TX_PIN);

  connectWiFi();
  secured_client.setInsecure();
  // initNTP();

  if (ENABLE_MQTT) {
    client.setServer(mqtt_server, MQTT_PORT);
    client.setKeepAlive(60);
    client.setSocketTimeout(5);
  }
  Serial.println("[SYSTEM] Ready!");
  WARNING_LEVEL_MM = WARNING_LEVEL_M * 1000.0f;
  EMPTY_LEVEL_MM = EMPTY_LEVEL_M * 1000.0f;
}

/* ================= LOOP ================= */
void loop() {
  connectWiFi();
  if (ENABLE_MQTT) {
    reconnectMQTT();
    client.loop();
  }

  if (ENABLE_SENSOR_SIM) {
    simulateWaterSensor();
  } else if (ENABLE_SENSOR_UART) {
    if (readWaterSensor(7)) {  // Pool 7 readings and remove outliers
      checkBlindSensor();
    }
  }

  if (ENABLE_SENSOR_UART) {
    if (millis() - lastSensorMillis > SENSOR_TIMEOUT) {
      resetSensorUART();
      // sensorOnline = false;
    }
  }

  if (millis() - mqttTimer >= MQTT_INTERVAL) {
    if (ENABLE_MQTT) publishMQTT();
    mqttTimer = millis();
  }

  static unsigned long lastBotPoll = 0;
  if (millis() - lastBotPoll > TG_POLL_INTERVAL) {
    if (WiFi.status() == WL_CONNECTED) {
      bot.getUpdates(bot.last_message_received + 1);
    }
    lastBotPoll = millis();
  }

  if (millis() - hbTimer >= HB_INTERVAL) {
    Serial.print("[HB] ");
    Serial.print(waterLevel_mm, 2);
    Serial.print(" mm | ");
    Serial.print(waterLevel_cm, 2);
    Serial.print(" cm | ");
    Serial.print(waterLevel_m, 2);
    if (blindActive) Serial.print(" | BLIND");
    if (!sensorOnline) Serial.print(" | SENSOR OFFLINE");
    Serial.println();
    hbTimer = millis();
  }
}