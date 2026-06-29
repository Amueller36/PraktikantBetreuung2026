#include <Arduino.h>
#include <SSD1306.h>
#include "config.h"

// ============================================================
// UEBUNG 05: MINI-FLAPPY
// ============================================================
// Spielidee:
// Der Spieler ist ein kleines Quadrat.
// Berühren des Touch Sensors gibt Auftrieb.
// Ohne Touch fällt der Spieler nach unten.
// Ziel: durch die Lücke in der Wand fliegen.

SSD1306 display(OLED_ADDRESS, OLED_SDA, OLED_SCL);

float birdY = 32;
float birdSpeed = 0;

int pipeX = SCREEN_W;
int gapY = 28;
const int gapH = 22;

int score = 0;
bool gameOver = false;

bool touchAktiv() {
  return digitalRead(TOUCH_PIN) == TOUCH_ACTIVE_STATE;
}

void neuesSpiel() {
  birdY = 32;
  birdSpeed = 0;
  pipeX = SCREEN_W;
  gapY = random(18, 42);
  score = 0;
  gameOver = false;
}

void setup() {
  Serial.begin(115200);
  randomSeed(analogRead(A0));
  pinMode(TOUCH_PIN, INPUT);

  display.init();
  display.clear();
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, "Mini-Flappy");
  display.drawString(0, 18, "Touch = hoch");
  display.drawString(0, 36, "TODOs loesen");
  display.display();
  delay(1500);
}

void loop() {
  if (gameOver) {
    display.clear();
    display.setFont(ArialMT_Plain_10);
    display.drawString(0, 0, "Game Over");
    display.drawString(0, 18, "Score: " + String(score));
    display.drawString(0, 40, "Touch = Neustart");
    display.display();

    if (touchAktiv()) {
      neuesSpiel();
      delay(300);
    }
    return;
  }

  // TODO 1:
  // Wenn der Touch Sensor berührt wird, soll birdSpeed negativ werden.
  // Negativ bedeutet hier: nach oben.
  // Tipp:
  // if (touchAktiv()) { birdSpeed = -2.5; }

  // TODO 2:
  // Schwerkraft: birdSpeed soll jedes Bild etwas größer werden.
  // Tipp:
  // birdSpeed += 0.18;

  birdY += birdSpeed;

  pipeX -= 2;
  if (pipeX < -10) {
    pipeX = SCREEN_W;
    gapY = random(18, 42);
    score++;
  }

  // TODO 3:
  // Wenn der Vogel oben oder unten aus dem Bild geht: gameOver = true.
  // Tipp:
  // if (birdY < 12 || birdY > SCREEN_H - 4) { gameOver = true; }

  bool pipeTrifftX = pipeX < 18 && pipeX + 10 > 10;
  bool inLuecke = birdY > gapY && birdY < gapY + gapH;

  // TODO 4:
  // Wenn pipeTrifftX true ist UND inLuecke false ist, ist Game Over.
  // Tipp:
  // if (pipeTrifftX && !inLuecke) { gameOver = true; }

  display.clear();
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, "Score: " + String(score));
  display.drawHorizontalLine(0, 10, SCREEN_W);

  display.fillRect(10, (int)birdY, 5, 5);
  display.fillRect(pipeX, 11, 10, gapY - 11);
  display.fillRect(pipeX, gapY + gapH, 10, SCREEN_H - (gapY + gapH));

  display.display();
  delay(35);
}
