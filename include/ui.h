// src/ui.h
#pragma once
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <vector>
#include <String.h>

namespace ui {
  void drawWelcome(TFT_eSPI &tft);
  void drawScanning(TFT_eSPI &tft);
  std::vector<String> scanSSIDs();
  void drawSSIDList(TFT_eSPI &tft, const std::vector<String>& ssids);
  bool getTouchPoint(XPT2046_Touchscreen &ts, TS_Point &p);
  int ssidIndexFromTouch(const TS_Point &p, int count);
  String getPasswordFromKeyboard(TFT_eSPI &tft, XPT2046_Touchscreen &ts, const String &ssid);
  void drawConnecting(TFT_eSPI &tft, const String &ssid);
  void drawConnectFailed(TFT_eSPI &tft, const String &ssid);
  void drawConnected(TFT_eSPI &tft, const String &ssid, const String &ip);
}
