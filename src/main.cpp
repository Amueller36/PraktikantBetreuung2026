#include <Arduino.h>
#include <SSD1306.h>
#include "config.h"

// ============================================================
// UEBUNG 04: MINI-PONG
// ============================================================
// Spielidee:
// Der Ball fliegt über den Bildschirm.
// Der Spieler bewegt mit dem Touch Sensor den Schläger nach oben.
// Ohne Touch fällt der Schläger langsam nach unten.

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
  display.drawString(0, 36, "TODOs loesen");
  display.display();
  delay(1500);
}

void loop() {
  bool beruehrt = touchAktiv();

  // TODO 1:
  // Bewege den Schläger.
  // Wenn beruehrt true ist, soll paddleY kleiner werden.
  // Sonst soll paddleY größer werden.
  // Tipp:
  // if (beruehrt) { paddleY -= 2; } else { paddleY += 1; }

  // TODO 2:
  // Begrenze den Schläger, damit er nicht aus dem Bildschirm verschwindet.
  // Tipp:
  // if (paddleY < 12) paddleY = 12;
  // if (paddleY > SCREEN_H - paddleH) paddleY = SCREEN_H - paddleH;

  ballX += ballVX;
  ballY += ballVY;

  if (ballY <= 12 || ballY >= SCREEN_H - 1) {
    ballVY = -ballVY;
  }

  if (ballX >= SCREEN_W - 2) {
    ballVX = -ballVX;
  }

  // TODO 3:
  // Prüfe, ob der Ball den Schläger trifft.
  // Bedingung:
  // ballX <= paddleX + paddleW
  // ballY liegt zwischen paddleY und paddleY + paddleH
  // Wenn ja: ballVX umdrehen und score erhöhen.

  // TODO 4:
  // Wenn der Ball links aus dem Bild fliegt, ist der Punkt verloren.
  // Tipp:
  // if (ballX < 0) { score = 0; resetBall(); }

  display.clear();
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, "Score: " + String(score));
  display.drawHorizontalLine(0, 10, SCREEN_W);

  display.fillRect(paddleX, paddleY, paddleW, paddleH);
  display.fillRect(ballX, ballY, 3, 3);

  display.display();
  delay(35);
}
