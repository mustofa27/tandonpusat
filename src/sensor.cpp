#include "config.h"
#include "sensor.h"
#include "outlier_filter.h"

bool readSingleSensorValue(uint16_t& dist_mm) {
  static uint8_t buffer[4];
  static uint8_t index = 0;
  unsigned long startWait = millis();

  while (millis() - startWait < 500) {
    while (sensorSerial.available()) {
      uint8_t b = sensorSerial.read();
      if (index == 0 && b != 0xFF) continue;
      buffer[index++] = b;

      if (index == 4) {
        index = 0;
        uint8_t checksum = buffer[0] + buffer[1] + buffer[2];
        if (checksum != buffer[3]) return false;
        dist_mm = (buffer[1] << 8) | buffer[2];
        return true;
      }
    }
    delay(10);
  }
  return false;
}

bool readWaterSensor(uint8_t sampleCount) {
  if (sampleCount < 1)  sampleCount = 1;
  if (sampleCount > 30) sampleCount = 30;

  uint16_t readings[30];
  uint8_t  validReadings = 0;

  for (uint8_t i = 0; i < sampleCount; i++) {
    uint16_t dist;
    if (readSingleSensorValue(dist)) readings[validReadings++] = dist;
    else i--;
    if (i < sampleCount - 1) delay(50);
  }

  if (validReadings == 0) return false;

  if (validReadings < 3) {
    uint32_t sum = 0;
    for (uint8_t i = 0; i < validReadings; i++) sum += readings[i];
    distance_mm = sum / validReadings;
  } else if (validReadings >= 7) {
    removeOutliersUsing3Means(readings, validReadings, distance_mm);
  } else {
    removeOutliersUsingClustering(readings, validReadings, distance_mm);
  }

  waterLevel_mm = constrain(HEIGHT_TANK_MM - distance_mm, 0, HEIGHT_TANK_MM);
  waterLevel_cm = waterLevel_mm / 10.0f;
  waterLevel_m  = waterLevel_mm / 1000.0f;

  lastSensorMillis = millis();
  if (!sensorOnline) Serial.println("[SENSOR ONLINE]");
  sensorOnline = true;
  return true;
}

void simulateWaterSensor() {
  if (manualOverride) return;
  static float sim_mm = 2000;
  static bool  turun  = true;
  static unsigned long lastSim = 0;
  if (millis() - lastSim < 7000) return;
  lastSim = millis();

  if (turun) {
    sim_mm -= 100;
    if (sim_mm <= 0) turun = false;
  } else {
    sim_mm += 100;
    if (sim_mm >= HEIGHT_TANK_MM) turun = true;
  }

  waterLevel_mm    = sim_mm;
  waterLevel_cm    = sim_mm / 10.0f;
  waterLevel_m     = sim_mm / 1000.0f;
  distance_mm      = HEIGHT_TANK_MM - sim_mm;
  blindActive      = (distance_mm <= BLIND_DISTANCE_MM);
  sensorOnline     = true;
  lastSensorMillis = millis();
}

void resetSensorUART() {
  Serial.println("[UART] Reset sensor UART...");
  sensorSerial.end();
  delay(200);
  sensorSerial.begin(9600, SERIAL_8N1, SENSOR_RX_PIN, SENSOR_TX_PIN);
  sensorOnline = true;
}

void checkBlindSensor() {
  static bool lastBlind = false;
  if (!sensorOnline) {
    blindActive = false;
    return;
  }
  if (!lastBlind && distance_mm <= BLIND_DISTANCE_MM)       blindActive = true;
  else if (lastBlind && distance_mm > (BLIND_DISTANCE_MM + 15)) blindActive = false;
  lastBlind = blindActive;
}

bool isTankFullByBlind() {
  return sensorOnline && blindActive;
}
