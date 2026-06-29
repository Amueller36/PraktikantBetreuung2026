#include <Arduino.h>
#include <SSD1306.h>
#include <DHT.h>
#include "config.h"

// ============================================================
// UEBUNG 02: TEMPERATUR + LUFTFEUCHTIGKEIT AUF D1
// ============================================================
// Ziel:
// Der Schüler lernt, wie man Messwerte von einem Sensor liest.
//
// Hardware für diese Übung:
// - Touch Sensor von D1 abziehen
// - Temperatur-/Luftfeuchtigkeitssensor auf D1 stecken
//
// Wichtig:
// In dieser Übung kann nicht gleichzeitig der Touch Sensor auf D1 stecken.
// D1 ist hier der Daten-Pin des Temperatur-/Feuchtigkeitssensors.

SSD1306 display(OLED_ADDRESS, OLED_SDA, OLED_SCL);
DHT dht(TEMP_HUM_PIN, TEMP_HUM_TYPE);

float temperatur = 0.0;
float luftfeuchtigkeit = 0.0;

unsigned long letzteMessung = 0;
const unsigned long messIntervall = 2000;

void zeichneStartbildschirm() {
  display.clear();
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, "Uebung 02");
  display.drawString(0, 16, "Temp + Feuchte");
  display.drawString(0, 32, "Sensor auf D1");
  display.display();
}

void setup() {
  Serial.begin(115200);

  display.init();
  display.clear();
  display.setFont(ArialMT_Plain_10);

  dht.begin();

  zeichneStartbildschirm();
  delay(1500);

  Serial.println("Temperatur-/Feuchtigkeitssensor auf D1 gestartet");
}

void loop() {
  if (millis() - letzteMessung >= messIntervall) {
    letzteMessung = millis();

    // TODO 1:
    // Lies die Temperatur vom Sensor.
    // Tipp:
    // temperatur = dht.readTemperature();

    // TODO 2:
    // Lies die Luftfeuchtigkeit vom Sensor.
    // Tipp:
    // luftfeuchtigkeit = dht.readHumidity();

    if (isnan(temperatur) || isnan(luftfeuchtigkeit)) {
      display.clear();
      display.setFont(ArialMT_Plain_10);
      display.drawString(0, 0, "Sensorfehler");
      display.drawString(0, 16, "Steckt er auf D1?");
      display.drawString(0, 32, "Typ DHT11?");
      display.display();

      Serial.println("Sensorfehler: Kein gueltiger Messwert");
      return;
    }

    display.clear();
    display.setFont(ArialMT_Plain_10);
    display.drawString(0, 0, "Klima-Monitor");

    // TODO 3:
    // Zeige die Temperatur auf dem OLED an.
    // Tipp:
    // display.drawString(0, 18, "Temp: " + String(temperatur) + " C");

    // TODO 4:
    // Zeige die Luftfeuchtigkeit auf dem OLED an.
    // Tipp:
    // display.drawString(0, 34, "Feuchte: " + String(luftfeuchtigkeit) + " %");

    // TODO 5:
    // Bonus: Wenn temperatur groesser als 28 ist, zeige "Warm!" an.
    // Sonst zeige "OK" an.
    // Tipp:
    // if (temperatur > 28) { ... } else { ... }

    display.display();

    Serial.print("Temperatur: ");
    Serial.print(temperatur);
    Serial.print(" C, Feuchtigkeit: ");
    Serial.print(luftfeuchtigkeit);
    Serial.println(" %");
  }
}
