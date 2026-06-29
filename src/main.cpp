#include <Arduino.h>
#include <SSD1306.h>
#include "config.h"

// ============================================================
// UEBUNG 01: TOUCH SENSOR + LED
// ============================================================
// Ziel:
// Der Schüler lernt die Grundidee eines Mikrocontrollers:
// 1. Einen Eingang lesen:  Touch Sensor auf D1
// 2. Eine Entscheidung treffen: if / else
// 3. Einen Ausgang schalten: LED
// 4. Text auf dem OLED anzeigen

SSD1306 display(OLED_ADDRESS, OLED_SDA, OLED_SCL);

// ------------------------------------------------------------
// FUNKTION: istTouchAktiv
// ------------------------------------------------------------
// Eine Funktion ist wie eine kleine Maschine:
// Sie bekommt Informationen, verarbeitet sie und gibt ein Ergebnis zurück.
// Diese Funktion soll true zurückgeben, wenn der Touch Sensor berührt wird.
bool istTouchAktiv() {
  int pinWert = digitalRead(TOUCH_PIN);

  // TODO 1:
  // Ersetze die nächste Zeile.
  // Der Touch Sensor ist aktiv, wenn pinWert gleich TOUCH_ACTIVE_STATE ist.
  // Tipp:
  // return pinWert == TOUCH_ACTIVE_STATE;
  return false;
}

void setup() {
  Serial.begin(115200);

  // INPUT bedeutet: Dieser Pin liest ein Signal.
  pinMode(TOUCH_PIN, INPUT);

  // OUTPUT bedeutet: Dieser Pin kann Strom ein- oder ausschalten.
  pinMode(LED_PIN, OUTPUT);

  display.init();
  display.clear();
  display.setFont(ArialMT_Plain_10);

  display.drawString(0, 0, "Uebung 01");
  display.drawString(0, 16, "Touch + LED");
  display.drawString(0, 32, "TODO 1 starten");
  display.display();

  delay(1500);
}

void loop() {
  bool beruehrt = istTouchAktiv();

  // TODO 2:
  // Wenn beruehrt true ist, soll die LED eingeschaltet werden.
  // Sonst soll sie ausgeschaltet werden.
  // Tipp:
  // if (beruehrt) {
  //   digitalWrite(LED_PIN, HIGH);
  // } else {
  //   digitalWrite(LED_PIN, LOW);
  // }

  display.clear();
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, "Uebung 01");
  display.drawString(0, 14, "Touch auf D1");

  // TODO 3:
  // Zeige auf dem OLED unterschiedlichen Text an.
  // Wenn beruehrt true ist: "Touch!"
  // Sonst: "Warte..."
  // Tipp: display.drawString(0, 36, "Text");

  // TODO 4:
  // Bonus: Gib im Serial Monitor aus, ob der Sensor berührt wird.
  // Tipp: Serial.println("Touch erkannt");

  display.display();
  delay(100);
}
