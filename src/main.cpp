#include <Arduino.h>
#include <SSD1306.h>
#include "config.h"

// ============================================================
// LOESUNG 06: FREIES ABSCHLUSSPROJEKT
// ============================================================
// Beispiel-Projekt: Klickzaehler
// Idee:
// - Jede neue Berührung zählt +1.
// - Die LED blinkt kurz als Feedback.
// - Auf dem OLED steht der aktuelle Zähler.
//
// Warum dieses Projekt gut ist:
// Es benutzt alles aus den ersten Übungen:
// Eingang lesen, alten Zustand merken, LED schalten und Display aktualisieren.

SSD1306 display(OLED_ADDRESS, OLED_SDA, OLED_SCL);

int zaehler = 0;
bool letzterTouch = false;
unsigned long ledAusZeit = 0;

bool touchAktiv() {
  return digitalRead(TOUCH_PIN) == TOUCH_ACTIVE_STATE;
}

void setup() {
  Serial.begin(115200);
  pinMode(TOUCH_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  display.init();
  display.clear();
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, "Freies Projekt");
  display.drawString(0, 18, "Klickzaehler");
  display.drawString(0, 36, "Touch auf D1");
  display.display();
  delay(1500);
}

void loop() {
  bool touch = touchAktiv();

  // LOESUNG TODO 1:
  // Projektidee als Kommentar:
  // Ich baue einen Klickzaehler. Jede neue Berührung zählt einen Punkt.

  // LOESUNG TODO 2:
  // Wir zählen nur bei einer NEUEN Berührung.
  // touch && !letzterTouch bedeutet:
  // Jetzt wird berührt, aber im letzten Durchlauf wurde noch nicht berührt.
  if (touch && !letzterTouch) {
    zaehler++;

    // LOESUNG TODO 3:
    // Die LED geht kurz an, damit der Benutzer sofort Feedback bekommt.
    // Wir merken uns eine Zeit, wann sie wieder ausgehen soll.
    digitalWrite(LED_PIN, HIGH);
    ledAusZeit = millis() + 120;

    Serial.println("Klick Nummer " + String(zaehler));
  }

  // LOESUNG TODO 4:
  // Die LED geht nach 120 ms wieder aus.
  // Das ist besser als delay(120), weil das Programm weiterlaufen kann.
  if (millis() > ledAusZeit) {
    digitalWrite(LED_PIN, LOW);
  }

  letzterTouch = touch;

  display.clear();
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, "Mein Projekt");
  display.drawString(0, 18, "Klicks: " + String(zaehler));

  // LOESUNG TODO 5:
  // Eigener Display-Text macht das Projekt persönlicher.
  // Gleichzeitig übt man, wie man Informationen sichtbar macht.
  if (touch) {
    display.drawString(0, 40, "Touch erkannt!");
  } else {
    display.drawString(0, 40, "Bereit...");
  }

  display.display();
  delay(50);
}
