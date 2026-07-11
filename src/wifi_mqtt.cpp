#include "config.h"
#include "wifi_mqtt.h"

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\n[WIFI] Connected");
}

void reconnectMQTT() {
  if (!ENABLE_MQTT) return;
  if (client.connected()) return;
  while (!client.connected()) {
    Serial.print("[MQTT] Connecting...");
    if (client.connect(mqtt_clientid, mqtt_user, mqtt_password)) {
      Serial.println("[MQTT] Connected");
    } else {
      Serial.println("FAIL");
      delay(2000);
      Serial.print(" state=");
      Serial.println(client.state());
    }
  }
}

void publishMQTT() {
  if (!ENABLE_MQTT) return;
  if (!sensorOnline) return;
  if (!client.connected()) return;
  waterLevel_m = waterLevel_mm / 1000.0f;
  if (abs(waterLevel_m - lastWaterLevel_m) < CHANGE_THRESH) return;

  char payload[16];
  snprintf(payload, sizeof(payload), "%.2f", waterLevel_m);
  bool ok = client.publish(mqtt_topic, payload, false);
  Serial.print("[MQTT] Publish: ");
  Serial.println(payload);
  Serial.print("[MQTT] Publish result = ");
  Serial.println(ok ? "OK" : "FAIL");

  lastWaterLevel_m = waterLevel_m;
}
