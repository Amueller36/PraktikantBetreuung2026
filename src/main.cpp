#include <Arduino.h>
#include <SSD1306.h>
#include "config.h"

// ============================================================
// MAIN-BRANCH: HARDWARE-TEST
// ============================================================
// Ziel:
// Wir testen, ob OLED, Touch Sensor auf D1 und LED grundsätzlich funktionieren.
// In diesem Branch muss der Schüler noch nichts programmieren.

SSD1306 display(OLED_ADDRESS, OLED_SDA, OLED_SCL);

bool touchIstAktiv() {
  int pinWert = digitalRead(TOUCH_PIN);
  return pinWert == TOUCH_ACTIVE_STATE;
}

void setup() {
  Serial.begin(115200);

  pinMode(TOUCH_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  display.init();
  display.clear();
  display.setFont(ArialMT_Plain_10);

  display.drawString(0, 0, "Crowtail Workshop");
  display.drawString(0, 16, "Touch: D1");
  display.drawString(0, 32, "LED: siehe config.h");
  display.display();

  delay(1500);
  Serial.println("Hardware-Test gestartet");
}

void loop() {
  bool beruehrt = touchIstAktiv();

  // Wenn der Touch Sensor berührt wird, schalten wir die LED ein.
  digitalWrite(LED_PIN, beruehrt ? HIGH : LOW);

  display.clear();
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, "Hardware-Test");
  display.drawString(0, 16, "Sensor-Port: D1");

  if (beruehrt) {
    display.drawString(0, 36, "Touch erkannt!");
  } else {
    display.drawString(0, 36, "Nicht beruehrt");
  }

  display.display();
  delay(100);
}
