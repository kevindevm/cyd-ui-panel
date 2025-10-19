#ifndef GLOBALS_H
#define GLOBALS_H

#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <SPI.h>

// Pines Touch CYD 2.8"
#define TOUCH_CS 33
#define TOUCH_IRQ 36

// Pines Backlight
#define TFT_BL 21
#define TFT_BACKLIGHT_ON HIGH

// Instancias globales
extern TFT_eSPI tft;
extern XPT2046_Touchscreen ts;
extern SPIClass mySpi;

#endif
