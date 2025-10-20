#pragma once
#include <WiFi.h>
#include <vector>

namespace wifi_helper {
    std::vector<String> scanNetworks();

    bool connectToWiFi(const char* ssid, const char* password, unsigned long timeoutMs = 15000);
    bool isWiFiConnected();

}

