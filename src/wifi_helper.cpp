#include "wifi_helper.h"
#include <WiFi.h>

void connectToWiFi(const char* ssid, const char* password) {
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Connected!");
}

bool isWiFiConnected() {
  return WiFi.status() == WL_CONNECTED;
}
