#include <Arduino.h>
#include <SSD1306.h>
#include <DHT.h>
#include "config.h"

// ============================================================
// LOESUNG 02: TEMPERATUR + LUFTFEUCHTIGKEIT AUF D1
// ============================================================
// Wichtig für diese Übung:
// - Touch Sensor von D1 abziehen
// - Temperatur-/Luftfeuchtigkeitssensor auf D1 stecken
// - In config.h prüfen, ob DHT11 oder DHT22 eingestellt ist

SSD1306 display(OLED_ADDRESS, OLED_SDA, OLED_SCL);
DHT dht(TEMP_HUM_PIN, TEMP_HUM_TYPE);

float temperatur = 0.0;
float luftfeuchtigkeit = 0.0;

unsigned long letzteMessung = 0;
const unsigned long messIntervall = 2000;

void zeichneStartbildschirm() {
  display.clear();
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, "Loesung 02");
  display.drawString(0, 16, "Temp + Feuchte");
  display.drawString(0, 32, "Sensor auf D1");
  display.display();
}

void setup() {
  Serial.begin(115200);

  display.init();
  display.clear();
  display.setFont(ArialMT_Plain_10);

  // dht.begin() startet die Sensor-Bibliothek.
  // Ohne diesen Aufruf kann die Bibliothek keine Messwerte holen.
  dht.begin();

  zeichneStartbildschirm();
  delay(1500);

  Serial.println("Temperatur-/Feuchtigkeitssensor auf D1 gestartet");
}

void loop() {
  // Wir messen nicht in jedem loop-Durchlauf.
  // DHT-Sensoren brauchen etwas Zeit zwischen Messungen.
  // millis() ist besser als delay(), weil das Programm dadurch erweiterbar bleibt.
  if (millis() - letzteMessung >= messIntervall) {
    letzteMessung = millis();

    // LOESUNG TODO 1:
    // readTemperature() fragt den Sensor nach der Temperatur in Grad Celsius.
    // Der Wert wird in einer float-Variable gespeichert, weil Kommazahlen möglich sind.
    temperatur = dht.readTemperature();

    // LOESUNG TODO 2:
    // readHumidity() fragt den Sensor nach der relativen Luftfeuchtigkeit in Prozent.
    luftfeuchtigkeit = dht.readHumidity();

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

    // LOESUNG TODO 3:
    // String(temperatur, 1) zeigt nur eine Nachkommastelle.
    // Das ist auf dem kleinen OLED lesbarer als sehr viele Kommastellen.
    display.drawString(0, 18, "Temp: " + String(temperatur, 1) + " C");

    // LOESUNG TODO 4:
    // Auch die Feuchtigkeit wird mit einer Nachkommastelle angezeigt.
    display.drawString(0, 34, "Feuchte: " + String(luftfeuchtigkeit, 1) + " %");

    // LOESUNG TODO 5:
    // Eine einfache if/else-Entscheidung macht aus einem Messwert eine Aussage.
    // So funktioniert später auch eine Warnung oder ein Alarm.
    if (temperatur > 28) {
      display.drawString(0, 50, "Status: Warm!");
    } else {
      display.drawString(0, 50, "Status: OK");
    }

    display.display();

    Serial.print("Temperatur: ");
    Serial.print(temperatur);
    Serial.print(" C, Feuchtigkeit: ");
    Serial.print(luftfeuchtigkeit);
    Serial.println(" %");
  }
}
