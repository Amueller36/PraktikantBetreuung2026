#pragma once
#include <Arduino.h>

// ============================================================
// ZENTRALE EINSTELLUNGEN FUER DEN WORKSHOP
// ============================================================
// Diese Datei ist der Ort, an dem wir Hardware-Pins einstellen.
// Dadurch muss man nicht in jedem Spiel lange suchen.

// ------------------------------------------------------------
// OLED Display
// ------------------------------------------------------------
// Diese Werte stammen aus deinem funktionierenden OLED-Code.
// GPIO14 = D5, GPIO12 = D6 beim ESP8266 NodeMCU.
// Falls dein OLED an einem anderen Port steckt, nur diese Werte ändern.
const int OLED_SDA = 14;
const int OLED_SCL = 12;
const int OLED_ADDRESS = 0x3c;

// Display-Groesse in Pixeln
const int SCREEN_W = 128;
const int SCREEN_H = 64;

// ------------------------------------------------------------
// D1-Port
// ------------------------------------------------------------
// In diesem Workshop benutzen wir D1 immer als einfachen Sensor-Port.
// Wichtig: In einer Übung steckt ENTWEDER der Touch Sensor ODER der
// Temperatur-/Luftfeuchtigkeitssensor auf D1. Nicht beide gleichzeitig.
#ifdef D1
  const int SENSOR_D1_PIN = D1;
#else
  const int SENSOR_D1_PIN = 5; // GPIO5 = D1 beim ESP8266 NodeMCU
#endif

// Touch Sensor V2 auf D1
const int TOUCH_PIN = SENSOR_D1_PIN;

// Die meisten Touch Sensoren liefern HIGH, wenn sie berührt werden.
// Falls die Anzeige falsch herum ist, HIGH zu LOW ändern.
const int TOUCH_ACTIVE_STATE = HIGH;

// Temperatur-/Luftfeuchtigkeitssensor auf D1
// Viele Crowtail/Grove Sensoren dieser Art sind DHT11-Module.
// Falls dein Modul DHT22/AM2302 ist, unten DHT11 zu DHT22 ändern.
const int TEMP_HUM_PIN = SENSOR_D1_PIN;
#define TEMP_HUM_TYPE DHT11

// ------------------------------------------------------------
// LED
// ------------------------------------------------------------
// Vorschlag: LED auf D3. Falls deine LED woanders steckt, hier ändern.
// Achtung bei ESP8266: D3/GPIO0 beim Einschalten nicht aktiv auf LOW ziehen.
#ifdef D3
  const int LED_PIN = D3;
#else
  const int LED_PIN = 0;
#endif
