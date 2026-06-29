# Crowtail Workshop: Touch, LED, Klima-Sensor und OLED-Spiele

Dieses Repository ist für einen ca. 6-stündigen Einstieg in Mikrocontroller-Programmierung mit einem 15-jährigen Praktikanten gedacht. Die Aufgaben sind bewusst klein, sichtbar und spielerisch: Sensor lesen, LED schalten, Werte anzeigen und einfache Spiele verändern.

Der Code ist auf Deutsch kommentiert. In den Aufgaben-Branches gibt es nummerierte `TODO`-Stellen. Zu jedem Aufgaben-Branch gibt es zusätzlich einen passenden `*-solution`-Branch mit fertiger Lösung und Kommentaren, warum die Lösung so gebaut wurde.

## Hardware-Annahme

| Bauteil | Port / Pin |
|---|---|
| OLED Display | `OLED_SDA = 14`, `OLED_SCL = 12`, Adresse `0x3c` |
| Touch Sensor V2 | D1 |
| Temperatur-/Luftfeuchtigkeitssensor | D1, aber nur in der Sensor-Übung statt Touch Sensor |
| LED | D3, falls frei |

Wichtig: Touch Sensor und Temperatur-/Feuchtigkeitssensor können nicht gleichzeitig auf D1 stecken. Für Branch `02-temperature-humidity-d1` wird der Touch Sensor abgezogen und der Temperatur-/Feuchtigkeitssensor auf D1 gesteckt.

Die zentrale Hardware-Konfiguration liegt in:

```text
include/config.h
```

## Branches benutzen

Alle Branches anzeigen:

```bash
git branch
```

Auf eine Übung wechseln:

```bash
git checkout 01-touch-led-basics
```

Auf die Lösung wechseln:

```bash
git checkout 01-touch-led-basics-solution
```

## Workshop-Branches

| Branch | Zweck |
|---|---|
| `main` | Hardware-Test: OLED + Touch auf D1 + LED |
| `01-touch-led-basics` | Touch lesen, LED schalten, OLED-Text anzeigen |
| `01-touch-led-basics-solution` | Lösung zu Übung 01 |
| `02-temperature-humidity-d1` | Temperatur und Luftfeuchtigkeit von D1 lesen |
| `02-temperature-humidity-d1-solution` | Lösung zu Übung 02 |
| `03-reaction-game` | Reaktionsspiel mit LED und Touch |
| `03-reaction-game-solution` | Lösung zu Übung 03 |
| `04-pong-guided` | Mini-Pong mit einfachen TODOs |
| `04-pong-guided-solution` | Lösung zu Übung 04 |
| `05-flappy-guided` | Mini-Flappy mit Kollisionen |
| `05-flappy-guided-solution` | Lösung zu Übung 05 |
| `06-free-build` | Freies Abschlussprojekt als Vorlage |
| `06-free-build-solution` | Beispiel-Lösung: Klickzähler |
| `07-space-invaders-showoff` | Space-Invaders-Showoff mit kleinen Änderungs-TODOs |
| `07-space-invaders-showoff-solution` | Lösung zu Branch 07 |
| `08-pong-touch-control` | Pong mit derselben Touch-Steuerung wie Space Invaders |
| `08-pong-touch-control-solution` | Lösung zu Branch 08 |
| `showoff` | Automatischer Space-Invaders-Demo-Modus ohne Aufgaben: das Spiel spielt sich selbst |

## Empfohlener Ablauf für 6 Stunden

1. **30 Minuten:** Hardware-Test auf `main`. OLED, Touch und LED prüfen.
2. **45 Minuten:** `01-touch-led-basics`. Erste `if`/`else`-Logik verstehen.
3. **45 Minuten:** `02-temperature-humidity-d1`. Sensorwerte lesen und anzeigen.
4. **60 Minuten:** `03-reaction-game`. Zustände und Zeitmessung mit `millis()`.
5. **60 Minuten:** `04-pong-guided`. Positionen, Bewegung und Kollisionen.
6. **60 Minuten:** `05-flappy-guided` oder `08-pong-touch-control`.
7. **Restzeit:** `07-space-invaders-showoff` vorführen oder `06-free-build` als eigenes Mini-Projekt.
8. **Showoff:** `showoff` starten, wenn am Ende ein fertiger Demo-Modus gezeigt werden soll.

## Touch-Steuerung in Branch 07 und 08

Nur ein Sensor erzeugt drei Bewegungsarten:

| Aktion | Bewegung |
|---|---|
| Nicht berühren | Spieler bewegt sich nach oben |
| Kurz berühren | Spieler bleibt stehen |
| Lange berühren | Spieler bewegt sich nach unten |

Die wichtige Idee: Ein Programm kann nicht nur lesen, **ob** ein Sensor aktiv ist, sondern auch **wie lange** er aktiv ist.


## Showoff-Branch

Der Branch `showoff` ist kein Aufgabenbranch. Er ist als kleine Vorführung gedacht: Ein Space-Invaders-ähnliches Spiel läuft automatisch auf dem OLED. Das Raumschiff sucht selbst einen Gegner, bewegt sich passend nach oben oder unten und schießt automatisch.

Starten:

```bash
git checkout showoff
```

Dieser Branch eignet sich gut als Motivation am Anfang oder als Abschluss am Ende des Praktikumstags.

## Gute Links zum Nachlesen

### Arduino und C++ Grundlagen

- Arduino Language Reference: https://www.arduino.cc/reference/en/
- `digitalRead()`: https://www.arduino.cc/reference/en/language/functions/digital-io/digitalread/
- `digitalWrite()`: https://www.arduino.cc/reference/en/language/functions/digital-io/digitalwrite/
- `pinMode()`: https://www.arduino.cc/reference/en/language/functions/digital-io/pinmode/
- `millis()`: https://www.arduino.cc/reference/en/language/functions/time/millis/
- `if` / `else`: https://www.arduino.cc/reference/en/language/structure/control-structure/if/

### ESP8266 / NodeMCU

- ESP8266 Arduino Core Dokumentation: https://arduino-esp8266.readthedocs.io/
- ESP8266 Arduino Core GitHub: https://github.com/esp8266/Arduino

### OLED Display

- ThingPulse ESP8266 OLED SSD1306 Library: https://github.com/ThingPulse/esp8266-oled-ssd1306
- SSD1306 OLED Controller, allgemein erklärt: https://learn.adafruit.com/monochrome-oled-breakouts

### Temperatur-/Luftfeuchtigkeitssensor

- Adafruit DHT Sensor Library: https://github.com/adafruit/DHT-sensor-library
- DHT Sensor Grundlagen: https://learn.adafruit.com/dht

### PlatformIO und Git

- PlatformIO Dokumentation: https://docs.platformio.org/
- PlatformIO Arduino Framework: https://docs.platformio.org/en/latest/frameworks/arduino.html
- Git Book auf Deutsch/Englisch: https://git-scm.com/book
- Git Branches erklärt: https://git-scm.com/book/en/v2/Git-Branching-Branches-in-a-Nutshell

## Typische Fehler und schnelle Checks

### OLED bleibt schwarz

- Stimmt `OLED_ADDRESS`? Meistens `0x3c`, manchmal `0x3d`.
- Stimmen `OLED_SDA` und `OLED_SCL` in `include/config.h`?
- Läuft wirklich der richtige Branch?

### Touch reagiert falsch herum

In `include/config.h` ändern:

```cpp
const int TOUCH_ACTIVE_STATE = HIGH;
```

Falls es invertiert ist:

```cpp
const int TOUCH_ACTIVE_STATE = LOW;
```

### DHT-Sensor zeigt Fehler

- Sensor steckt auf D1?
- Touch Sensor vorher abgezogen?
- In `include/config.h` den Typ prüfen:

```cpp
#define TEMP_HUM_TYPE DHT11
```

oder:

```cpp
#define TEMP_HUM_TYPE DHT22
```
