#include <Arduino.h>
#include <SSD1306.h>
#include "config.h"

// ============================================================
// LOESUNG 04: MINI-PONG
// ============================================================
// In Pong geht es um Positionen und Kollisionen.
// Fast alles sind einfache Zahlen: x/y-Position, Geschwindigkeit, Score.

SSD1306 display(OLED_ADDRESS, OLED_SDA, OLED_SCL);

int ballX = 64;
int ballY = 32;
int ballVX = 2;
int ballVY = 1;

int paddleY = 24;
const int paddleX = 4;
const int paddleW = 3;
const int paddleH = 16;

int score = 0;

bool touchAktiv() {
  return digitalRead(TOUCH_PIN) == TOUCH_ACTIVE_STATE;
}

void resetBall() {
  ballX = 64;
  ballY = 32;
  ballVX = 2;
  ballVY = random(0, 2) == 0 ? 1 : -1;
}

void setup() {
  Serial.begin(115200);
  randomSeed(analogRead(A0));

  pinMode(TOUCH_PIN, INPUT);

  display.init();
  display.clear();
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, "Mini-Pong");
  display.drawString(0, 18, "Touch = hoch");
  display.drawString(0, 36, "Loesung");
  display.display();
  delay(1500);
}

void loop() {
  bool beruehrt = touchAktiv();

  // LOESUNG TODO 1:
  // Der Schläger hat nur eine y-Position.
  // Kleineres y bedeutet auf dem Display: weiter oben.
  // Größeres y bedeutet: weiter unten.
  if (beruehrt) {
    paddleY -= 2;
  } else {
    paddleY += 1;
  }

  // LOESUNG TODO 2:
  // Grenzen verhindern, dass der Schläger aus dem sichtbaren Bereich läuft.
  // Oben lassen wir Platz für die HUD-Zeile, deshalb 12 statt 0.
  if (paddleY < 12) paddleY = 12;
  if (paddleY > SCREEN_H - paddleH) paddleY = SCREEN_H - paddleH;

  ballX += ballVX;
  ballY += ballVY;

  if (ballY <= 12 || ballY >= SCREEN_H - 1) {
    ballVY = -ballVY;
  }

  if (ballX >= SCREEN_W - 2) {
    ballVX = -ballVX;
  }

  // LOESUNG TODO 3:
  // Eine Kollision prüfen wir getrennt für X und Y.
  // X: Der Ball ist weit genug links beim Schläger.
  // Y: Der Ball liegt zwischen oberer und unterer Kante des Schlägers.
  bool trifftSchlaegerX = ballX <= paddleX + paddleW && ballX >= paddleX;
  bool trifftSchlaegerY = ballY >= paddleY && ballY <= paddleY + paddleH;

  if (trifftSchlaegerX && trifftSchlaegerY && ballVX < 0) {
    ballVX = -ballVX;
    score++;
  }

  // LOESUNG TODO 4:
  // Wenn der Ball links aus dem Bild fliegt, hat der Spieler verfehlt.
  // Wir setzen Score und Ball zurück, damit sofort eine neue Runde startet.
  if (ballX < 0) {
    score = 0;
    resetBall();
  }

  display.clear();
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, "Score: " + String(score));
  display.drawHorizontalLine(0, 10, SCREEN_W);

  display.fillRect(paddleX, paddleY, paddleW, paddleH);
  display.fillRect(ballX, ballY, 3, 3);

  display.display();
  delay(35);
}
