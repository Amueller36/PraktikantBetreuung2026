#include <Arduino.h>
#include <SSD1306.h>
#include "config.h"

// ============================================================
// UEBUNG 06: FREIES ABSCHLUSSPROJEKT
// ============================================================
// Ziel:
// Der Schüler baut etwas Eigenes.
// Beispiele:
// - Klickzähler
// - Mini-Alarmanlage
// - Reaktions-Timer
// - Virtuelles Haustier
// - Geheimcode mit Touch Sensor

SSD1306 display(OLED_ADDRESS, OLED_SDA, OLED_SCL);

int zaehler = 0;
bool letzterTouch = false;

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
  display.drawString(0, 18, "Baue etwas!");
  display.drawString(0, 36, "Touch auf D1");
  display.display();
  delay(1500);
}

void loop() {
  bool touch = touchAktiv();

  // TODO 1:
  // Wähle eine Projektidee.
  // Schreibe sie als Kommentar hier hin.
  // Beispiel: Ich baue einen Klickzaehler.

  // TODO 2:
  // Reagiere auf eine neue Berührung.
  // Wichtig: Wir zählen nur, wenn vorher nicht berührt wurde.
  if (touch && !letzterTouch) {
    // Beispiel-Code: zaehler hochzählen.
    zaehler++;

    // TODO 3:
    // Schalte die LED kurz ein oder ändere eine Variable.
    // Tipp: digitalWrite(LED_PIN, HIGH);
  }

  // TODO 4:
  // Wenn nicht berührt wird, kann die LED wieder ausgehen.
  // Tipp: if (!touch) { digitalWrite(LED_PIN, LOW); }

  letzterTouch = touch;

  display.clear();
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, "Mein Projekt");
  display.drawString(0, 18, "Zaehler: " + String(zaehler));

  // TODO 5:
  // Zeige eigene Texte auf dem Display an.
  // Beispiel:
  // display.drawString(0, 40, "Hallo!");

  display.display();
  delay(50);
}
