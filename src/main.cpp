#include <Arduino.h>
#include <SSD1306.h>
#include "config.h"

// ============================================================
// LOESUNG 01: TOUCH SENSOR + LED
// ============================================================
// Diese Datei ist die fertige Lösung zur Übung 01.
// Zu jedem ehemaligen TODO steht hier ein Kommentar:
// - was gemacht wird
// - warum es so gemacht wird

SSD1306 display(OLED_ADDRESS, OLED_SDA, OLED_SCL);

// ------------------------------------------------------------
// FUNKTION: istTouchAktiv
// ------------------------------------------------------------
// Diese Funktion kapselt das Lesen des Touch Sensors.
// Vorteil: Im loop() müssen wir nicht immer wieder digitalRead(...)
// schreiben, sondern können verständlich fragen: istTouchAktiv()?
bool istTouchAktiv() {
  int pinWert = digitalRead(TOUCH_PIN);

  // LOESUNG TODO 1:
  // digitalRead() liefert HIGH oder LOW.
  // In config.h steht, welcher Wert bei unserem Sensor "berührt" bedeutet.
  // Der Vergleich mit == ergibt true oder false.
  return pinWert == TOUCH_ACTIVE_STATE;
}

void setup() {
  Serial.begin(115200);

  pinMode(TOUCH_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  display.init();
  display.clear();
  display.setFont(ArialMT_Plain_10);

  display.drawString(0, 0, "Loesung 01");
  display.drawString(0, 16, "Touch + LED");
  display.drawString(0, 32, "Touch auf D1");
  display.display();

  delay(1500);
}

void loop() {
  bool beruehrt = istTouchAktiv();

  // LOESUNG TODO 2:
  // if bedeutet: Wenn die Bedingung true ist, führe den ersten Block aus.
  // else bedeutet: Sonst führe den zweiten Block aus.
  // So koppeln wir den Eingang Touch Sensor direkt an den Ausgang LED.
  if (beruehrt) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    digitalWrite(LED_PIN, LOW);
  }

  display.clear();
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, "Loesung 01");
  display.drawString(0, 14, "Touch auf D1");

  // LOESUNG TODO 3:
  // Das Display zeigt denselben Zustand an, den auch die LED zeigt.
  // Dadurch kann man sofort sehen, ob der Sensor richtig gelesen wird.
  if (beruehrt) {
    display.drawString(0, 36, "Touch erkannt!");
  } else {
    display.drawString(0, 36, "Warte...");
  }

  // LOESUNG TODO 4:
  // Der Serial Monitor ist beim Debuggen hilfreich.
  // Debuggen bedeutet: Wir schauen nach, was das Programm gerade denkt.
  if (beruehrt) {
    Serial.println("Touch erkannt");
  } else {
    Serial.println("Nicht beruehrt");
  }

  display.display();
  delay(100);
}
