#include <Arduino.h>
#include <SSD1306.h>
#include "config.h"

// ============================================================
// LOESUNG 05: MINI-FLAPPY
// ============================================================
// In dieser Lösung sieht man zwei typische Spiel-Mechaniken:
// 1. Schwerkraft verändert die Geschwindigkeit.
// 2. Kollisionen lösen Game Over aus.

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
  display.drawString(0, 36, "Loesung");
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

  // LOESUNG TODO 1:
  // Wenn der Touch Sensor berührt wird, bekommt der Vogel Auftrieb.
  // Negativer Speed bedeutet: y wird kleiner, also bewegt sich der Vogel nach oben.
  if (touchAktiv()) {
    birdSpeed = -2.5;
  }

  // LOESUNG TODO 2:
  // Schwerkraft bedeutet: Die Geschwindigkeit nach unten wird jedes Bild größer.
  // Dadurch fällt der Vogel immer schneller, wenn man nicht berührt.
  birdSpeed += 0.18;

  birdY += birdSpeed;

  pipeX -= 2;
  if (pipeX < -10) {
    pipeX = SCREEN_W;
    gapY = random(18, 42);
    score++;
  }

  // LOESUNG TODO 3:
  // Das Spielfeld beginnt unter der HUD-Linie bei y=12.
  // Wenn der Vogel darüber oder unten aus dem Bild fliegt, ist das Spiel vorbei.
  if (birdY < 12 || birdY > SCREEN_H - 5) {
    gameOver = true;
  }

  bool pipeTrifftX = pipeX < 18 && pipeX + 10 > 10;
  bool inLuecke = birdY > gapY && birdY < gapY + gapH;

  // LOESUNG TODO 4:
  // Game Over passiert nur, wenn zwei Dinge gleichzeitig stimmen:
  // 1. Der Vogel ist horizontal bei der Wand.
  // 2. Der Vogel ist NICHT in der Lücke.
  if (pipeTrifftX && !inLuecke) {
    gameOver = true;
  }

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
