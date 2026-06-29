#include <Arduino.h>
#include <SSD1306.h>
#include "config.h"

// ============================================================
// LOESUNG 03: REAKTIONSSPIEL
// ============================================================
// Dieses Programm zeigt eine wichtige Programmieridee:
// Ein Spiel hat Zustände. Je nach Zustand reagiert der Code anders.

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

    // LOESUNG TODO 1:
    // Der Touch startet eine neue Runde.
    // millis() merkt sich den Startzeitpunkt.
    // random(1500, 4500) sorgt dafür, dass das Signal nicht vorhersehbar ist.
    if (beruehrt) {
      startZeit = millis();
      naechstesSignalNach = random(1500, 4500);
      zustand = WARTEN_AUF_SIGNAL;
      text("Warte...", "Nicht zu frueh!", "");
      delay(300); // kleiner Schutz, damit der Start-Touch nicht als Frühstart zählt
    }
  }

  else if (zustand == WARTEN_AUF_SIGNAL) {
    // LOESUNG TODO 2:
    // Wenn der Spieler zu früh berührt, ist die Runde ungültig.
    // Das macht das Spiel fair: Man darf nicht einfach gedrückt halten.
    if (beruehrt) {
      zustand = WARTEN_AUF_START;
      text("Zu frueh!", "Nochmal starten", "Touch loslassen");
      digitalWrite(LED_PIN, LOW);
      delay(900);
      text("Reaktionsspiel", "Touch auf D1", "Zum Start beruehren");
      return;
    }

    if (millis() - startZeit >= naechstesSignalNach) {
      signalZeit = millis();
      digitalWrite(LED_PIN, HIGH);
      text("JETZT!", "Touch beruehren!", "");
      zustand = SIGNAL_IST_AN;
    }
  }

  else if (zustand == SIGNAL_IST_AN) {
    // LOESUNG TODO 3:
    // Die Reaktionszeit ist die Differenz zwischen Jetzt und dem Signal-Zeitpunkt.
    // Beispiel: Signal bei 5000 ms, Touch bei 5320 ms => 320 ms Reaktionszeit.
    if (beruehrt) {
      reaktionsZeit = millis() - signalZeit;
      digitalWrite(LED_PIN, LOW);
      zustand = ERGEBNIS_ANZEIGEN;
    }
  }

  else if (zustand == ERGEBNIS_ANZEIGEN) {
    // LOESUNG TODO 4:
    // Ein Rekord ist nur dann ein Rekord, wenn die neue Zeit kleiner ist.
    // Kleinere Reaktionszeit = schneller reagiert.
    if (reaktionsZeit < besteZeit) {
      besteZeit = reaktionsZeit;
    }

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
