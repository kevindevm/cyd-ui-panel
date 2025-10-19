// src/ui.cpp
#include "ui.h"
#include <WiFi.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include "wifi_helper.h"

using std::vector;

static const int SSID_LIST_Y = 40;
static const int SSID_ITEM_H = 28;

void ui::drawWelcome(TFT_eSPI &tft){
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE);
  tft.drawString("CONFIGURACION WIFI", tft.width()/2, 20);
}

void ui::drawScanning(TFT_eSPI &tft){
  tft.fillRect(0,40,tft.width(),tft.height()-40,TFT_BLACK);
  tft.setTextDatum(TL_DATUM);
  tft.setTextSize(2);
  tft.drawString("Escaneando redes...", 8, 50);
}

vector<String> ui::scanSSIDs(){
  return wifi_helper::scanNetworks();
}

void ui::drawSSIDList(TFT_eSPI &tft, const vector<String>& ssids){
  tft.fillRect(0,40,tft.width(),tft.height()-40,TFT_BLACK);
  tft.setTextDatum(TL_DATUM);
  tft.setTextSize(2);
  for(size_t i=0;i<ssids.size() && i<8;i++){
    int y = SSID_LIST_Y + i*SSID_ITEM_H;
    tft.drawRect(6, y-6, tft.width()-12, SSID_ITEM_H-4, TFT_DARKGREY);
    tft.drawString(ssids[i], 12, y-2);
  }
}

bool ui::getTouchPoint(XPT2046_Touchscreen &ts, TS_Point &p){
  if(!ts.touched()) return false;
  p = ts.getPoint();
  // map coords if needed (depends on rotation)
  // For many setups need to swap x/y and scale; user may need to adjust calibration
  return true;
}

int ui::ssidIndexFromTouch(const TS_Point &p, int count){
  // basic mapping assuming list drawn at SSID_LIST_Y with SSID_ITEM_H
  int y = p.y;
  // if coords are not matched, user must calibrate - this is a guess
  int idx = (y - SSID_LIST_Y) / SSID_ITEM_H;
  if(idx < 0 || idx >= count) return -1;
  return idx;
}

String ui::getPasswordFromKeyboard(TFT_eSPI &tft, XPT2046_Touchscreen &ts, const String &ssid){
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.drawString("Clave para:", tft.width()/2, 20);
  tft.drawString(ssid, tft.width()/2, 40);
  String pwd = "";
  // simple keyboard layout (rows)
  const char* rows[] = {
    "1234567890",
    "qwertyuiop",
    "asdfghjkl-",
    "zxcvbnm._",
    "< OK"
  };
  const int rowsN = 5;
  int keyH = 38;
  int y0 = 80;
  for(int r=0;r<rowsN;r++){
    const char* row = rows[r];
    int n = strlen(row);
    int keyW = tft.width() / n;
    for(int k=0;k<n;k++){
      int x = k*keyW;
      int y = y0 + r*keyH;
      tft.drawRect(x+2,y,keyW-4,keyH-4,TFT_WHITE);
      char ch = row[k];
      String s; s += ch;
      tft.drawCentreString(s, x + keyW/2, y + keyH/2 - 6, 2);
    }
  }
  // input area
  tft.drawRect(6, 60, tft.width()-12, 18, TFT_WHITE);
  tft.setTextDatum(TL_DATUM);
  while(true){
    if(ts.touched()){
      TS_Point p = ts.getPoint();
      int ry = p.y;
      if(ry >= y0){
        int r = (ry - y0) / keyH;
        if(r < 0 || r >= rowsN) continue;
        int n = strlen(rows[r]);
        int keyW = tft.width() / n;
        int k = p.x / keyW;
        if(k<0 || k>=n) continue;
        char ch = rows[r][k];
        if(ch == '<'){ // back or OK depending on position
          // if pressed back (we put '<' as first char of last row)
          if(r==rowsN-1 && k==0){
            if(pwd.length()>0) pwd.remove(pwd.length()-1);
          }
        } else if(ch == ' ') {
          // ignore
        } else if(ch == 'O' && r==rowsN-1) { // OK pressed (approx)
          return pwd;
        } else {
          pwd += ch;
        }
        // redraw input
        tft.fillRect(8,62,tft.width()-16,14,TFT_BLACK);
        tft.setTextColor(TFT_WHITE);
        tft.drawString(pwd, 10, 62);
        delay(250); // simple debounce
      }
    }
    delay(20);
  }
  return pwd;
}

void ui::drawConnecting(TFT_eSPI &tft, const String &ssid){
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.drawString("Conectando a", tft.width()/2, tft.height()/2 - 10);
  tft.drawString(ssid, tft.width()/2, tft.height()/2 + 10);
}

void ui::drawConnectFailed(TFT_eSPI &tft, const String &ssid){
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.drawString("Fallo al conectar", tft.width()/2, tft.height()/2);
}

void ui::drawConnected(TFT_eSPI &tft, const String &ssid, const String &ip){
  tft.fillScreen(TFT_BLACK);
  tft.setTextDatum(MC_DATUM);
  tft.drawString("Conectado", tft.width()/2, 20);
  tft.drawString(ssid, tft.width()/2, 50);
  tft.drawString("IP: " + ip, tft.width()/2, 80);
  delay(1000);
}
