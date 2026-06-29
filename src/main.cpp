#include <Arduino.h>
#include <SSD1306.h>
#include "config.h"

// ============================================================
// UEBUNG 03: REAKTIONSSPIEL
// ============================================================
// Spielidee:
// 1. Auf dem Display steht "Warte...".
// 2. Nach einer zufälligen Zeit geht die LED an.
// 3. Der Schüler muss so schnell wie möglich den Touch Sensor berühren.
// 4. Die Reaktionszeit wird auf dem OLED angezeigt.

SSD1306 display(OLED_ADDRESS, OLED_SDA, OLED_SCL);

enum SpielZustand {
  WARTEN_AUF_START,
  WARTEN_AUF_SIGNAL,
  SIGNAL_IST_AN,
  ERGEBNIS_ANZEIGEN
};

SpielZustand zustand = WARTEN_AUF_START;

unsigned long startZeit = 0;
unsigned long signalZeit = 0;
unsigned long reaktionsZeit = 0;
unsigned long naechstesSignalNach = 0;

int besteZeit = 9999;

bool touchAktiv() {
  int pinWert = digitalRead(TOUCH_PIN);
  return pinWert == TOUCH_ACTIVE_STATE;
}

void text(String zeile1, String zeile2, String zeile3) {
  display.clear();
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, zeile1);
  display.drawString(0, 18, zeile2);
  display.drawString(0, 36, zeile3);
  display.display();
}

void setup() {
  Serial.begin(115200);
  randomSeed(analogRead(A0));

  pinMode(TOUCH_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  display.init();
  text("Reaktionsspiel", "Touch auf D1", "Zum Start beruehren");
}

void loop() {
  bool beruehrt = touchAktiv();

  if (zustand == WARTEN_AUF_START) {
    digitalWrite(LED_PIN, LOW);

    // TODO 1:
    // Wenn der Touch Sensor beruehrt wird, soll das Spiel starten.
    // Tipp:
    // if (beruehrt) { ... }
    // In den Klammern brauchst du:
    // startZeit = millis();
    // naechstesSignalNach = random(1500, 4500);
    // zustand = WARTEN_AUF_SIGNAL;
    // text("Warte...", "Nicht zu frueh!", "");
  }

  else if (zustand == WARTEN_AUF_SIGNAL) {
    // TODO 2:
    // Falls der Spieler zu frueh beruehrt, soll er neu starten muessen.
    // Tipp: if (beruehrt) { zustand = WARTEN_AUF_START; text(...); }

    if (millis() - startZeit >= naechstesSignalNach) {
      signalZeit = millis();
      digitalWrite(LED_PIN, HIGH);
      text("JETZT!", "Touch beruehren!", "");
      zustand = SIGNAL_IST_AN;
    }
  }

  else if (zustand == SIGNAL_IST_AN) {
    // TODO 3:
    // Wenn beruehrt wird, berechne die Reaktionszeit.
    // Tipp:
    // reaktionsZeit = millis() - signalZeit;
    // digitalWrite(LED_PIN, LOW);
    // zustand = ERGEBNIS_ANZEIGEN;
  }

  else if (zustand == ERGEBNIS_ANZEIGEN) {
    // TODO 4:
    // Wenn reaktionsZeit kleiner als besteZeit ist, speichere den neuen Rekord.
    // Tipp: if (reaktionsZeit < besteZeit) { besteZeit = reaktionsZeit; }

    display.clear();
    display.setFont(ArialMT_Plain_10);
    display.drawString(0, 0, "Ergebnis");
    display.drawString(0, 18, "Zeit: " + String(reaktionsZeit) + " ms");
    display.drawString(0, 34, "Best: " + String(besteZeit) + " ms");
    display.drawString(0, 50, "Touch = Neustart");
    display.display();

    delay(700);

    if (touchAktiv()) {
      zustand = WARTEN_AUF_START;
      text("Reaktionsspiel", "Touch auf D1", "Zum Start beruehren");
      delay(500);
    }
  }

  delay(20);
}
