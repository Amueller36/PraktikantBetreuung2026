# Crowtail Workshop: Touch, LED, Sensor und Mini-Spiele

Dieses Repository ist für einen 6-Stunden-Workshop mit einem Schüler ohne Programmiererfahrung gedacht.
Der Code ist absichtlich langsam erklärt, mit deutschen Kommentaren und nummerierten TODO-Aufgaben.

## Hardware-Grundidee

| Bauteil | Port |
|---|---|
| OLED Display | Pins aus `include/config.h`, standardmäßig GPIO14/GPIO12 |
| Touch Sensor V2 | D1 |
| Temperatur-/Luftfeuchtigkeitssensor | D1, aber nur in der Sensor-Übung statt Touch Sensor |
| LED | D3, falls frei |

Wichtig: Touch Sensor und Temperatur-/Feuchtigkeitssensor können nicht gleichzeitig auf D1 stecken. Für die Sensor-Übung wird der Touch Sensor von D1 abgezogen und der Temperatur-/Feuchtigkeitssensor auf D1 gesteckt.

## Branches

```bash
git branch
```

| Branch | Inhalt |
|---|---|
| `main` | Hardware-Test: OLED + Touch auf D1 + LED |
| `01-touch-led-basics` | Erste Programmierübung: Touch lesen und LED schalten |
| `02-temperature-humidity-d1` | Temperatur und Luftfeuchtigkeit auf dem OLED anzeigen |
| `03-reaction-game` | Reaktionsspiel mit Touch und LED |
| `04-pong-guided` | Pong-Grundgerüst mit TODOs |
| `05-flappy-guided` | Flappy-Bird-Grundgerüst mit TODOs |
| `06-free-build` | Freies Abschlussprojekt |
| `07-space-invaders-showoff` | Cooles Space-Invaders-Minispiel mit Touch-Steuerung |
| `08-pong-touch-control` | Pong mit derselben Touch-Steuerung wie Space Invaders |

Branch wechseln:

```bash
git checkout 01-touch-led-basics
```

## Spezielle Touch-Steuerung in Branch 07 und 08

In den Showoff-Spielen wird nur ein Touch Sensor benutzt:

| Aktion | Bewegung |
|---|---|
| Nicht berühren | Spieler bewegt sich nach oben |
| Kurz berühren | Spieler bleibt stehen |
| Länger gedrückt halten | Spieler bewegt sich nach unten |

Dadurch kann der Schüler ein Spiel mit nur einem Sensor steuern.

## Vor dem Unterricht testen

1. `main` hochladen.
2. Prüfen, ob OLED Text zeigt.
3. Touch Sensor auf D1 berühren.
4. Prüfen, ob die LED reagiert.
5. Dann Branches nacheinander verwenden.

## Hinweis zu D1

D1 ist beim ESP8266 meistens GPIO5. In diesem Workshop benutzen wir D1 bewusst als einheitlichen Sensor-Port, damit der Schüler nicht ständig Pins wechseln muss.
