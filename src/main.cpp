#include <Arduino.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "globals.h"
#include "ui.h"
#include "switches.h"
#include "wifi_helper.h"

const char* remoteStateURL = "https://raw.githubusercontent.com/kevindevm/mything/refs/heads/main/switches.json";
unsigned long lastRemoteCheck = 0;
const unsigned long REMOTE_INTERVAL = 15000; // ms

void setup() {
    Serial.begin(115200);
    delay(100);

    tft.init();
    tft.setRotation(1);
    tft.fillScreen(TFT_BLACK);

    pinMode(TFT_BL, OUTPUT);
    digitalWrite(TFT_BL, TFT_BACKLIGHT_ON);

    mySpi.begin(25, 39, 32, TOUCH_CS); // CLK, MISO, MOSI, CS
    ts.begin();
    ts.setRotation(1);

    ui::drawWelcome(tft);
    delay(500);

    switches::init(tft, ts);
    ui::drawScanning(tft);
    auto ssids = wifi_helper::scanNetworks();
    ui::drawSSIDList(tft, ssids);

    int choice = -1;
    String password;
    while(choice < 0) {
        TS_Point p;
        if(ui::getTouchPoint(ts, p)) {
            choice = ui::ssidIndexFromTouch(p, ssids.size());
            if(choice >= 0 && choice < (int)ssids.size()) {
                String ssid = ssids[choice];
                password = ui::getPasswordFromKeyboard(tft, ts, ssid);
                ui::drawConnecting(tft, ssid);
                if(wifi_helper::connectToWiFi(ssid.c_str(), password.c_str(), 15000)) {
                    ui::drawConnected(tft, ssid, WiFi.localIP().toString());
                    break;
                } else {
                    ui::drawConnectFailed(tft, ssid);
                    choice = -1;
                    delay(1200);
                    ui::drawSSIDList(tft, ssids);
                }
            }
        }
        delay(20);
    }

    switches::drawAll();
    lastRemoteCheck = millis();
}

void loop() {
    switches::handleTouch();

    if(millis() - lastRemoteCheck > REMOTE_INTERVAL) {
        lastRemoteCheck = millis();
        if(wifi_helper::isWiFiConnected()) {
            HTTPClient http;
            http.begin(remoteStateURL);
            int code = http.GET();
            if(code == 200) {
                String payload = http.getString();
                DynamicJsonDocument doc(512);
                if(!deserializeJson(doc, payload)) {
                    JsonArray arr = doc["switches"].as<JsonArray>();
                    if(arr.size() >= switches::COUNT) {
                        for(size_t i=0;i<switches::COUNT;i++){
                            switches::setState(i, arr[i], true);
                        }
                    }
                }
            }
            http.end();
        }
    }
    delay(20);
}
