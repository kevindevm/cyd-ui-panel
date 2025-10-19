#pragma once
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>

namespace switches {

struct Switch {
    int x, y, w, h;
    bool state;
};

constexpr int COUNT = 8;

void init(TFT_eSPI& tft, XPT2046_Touchscreen& ts);
void drawAll();
void setState(int index, bool state, bool redraw = true);
void handleTouch();

} // namespace switches
