#include "switches.h"
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <Arduino.h>

namespace switches {

TFT_eSPI* _tft = nullptr;
XPT2046_Touchscreen* _ts = nullptr;

Switch switches[COUNT] = {
  {20, 50, 80, 40, false},
  {120, 50, 80, 40, false},
  {20, 110, 80, 40, false},
  {120, 110, 80, 40, false},
  {20, 170, 80, 40, false},
  {120, 170, 80, 40, false},
  {20, 230, 80, 40, false},
  {120, 230, 80, 40, false},
};

void init(TFT_eSPI& tft, XPT2046_Touchscreen& ts) {
  _tft = &tft;
  _ts = &ts;
}

void drawAll() {
  if(!_tft) return;
  for(int i=0;i<COUNT;i++){
    _tft->fillRect(switches[i].x, switches[i].y, switches[i].w, switches[i].h,
      switches[i].state ? TFT_GREEN : TFT_RED);
  }
}

void setState(int index, bool state, bool redraw) {
  if(index < 0 || index >= COUNT) return;
  switches[index].state = state;
  if(redraw && _tft){
    _tft->fillRect(switches[index].x, switches[index].y, switches[index].w, switches[index].h,
      switches[index].state ? TFT_GREEN : TFT_RED);
  }
}

void handleTouch() {
  if(!_ts || !_tft) return;
  if(_ts->tirqTouched() && _ts->touched()){
    TS_Point p = _ts->getPoint();
    for(int i=0;i<COUNT;i++){
      if(p.x >= switches[i].x && p.x <= switches[i].x + switches[i].w &&
         p.y >= switches[i].y && p.y <= switches[i].y + switches[i].h){
        switches[i].state = !switches[i].state;
        Serial.printf("Switch %d touched, state: %d\n", i, switches[i].state);
        _tft->fillRect(switches[i].x, switches[i].y, switches[i].w, switches[i].h,
                       switches[i].state ? TFT_GREEN : TFT_RED);
      }
    }
    delay(100); // debounce simple
  }
}

} // namespace switches
