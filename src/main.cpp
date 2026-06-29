#include <Arduino.h>
#include <SSD1306.h>
#include "config.h"

// ============================================================
// BRANCH 08: PONG MIT DERSELBEN TOUCH-STEUERUNG
// ============================================================
// Ziel:
// Dies ist der Lösungsbranch: Pong wird genauso gesteuert wie Space Invaders.
// Dadurch merkt der Schüler: Dieselbe Eingabe-Logik kann man in
// verschiedenen Spielen wiederverwenden.
//
// Steuerung mit NUR EINEM Touch Sensor auf D1:
// - Nicht berühren       -> Schläger bewegt sich nach oben
// - Kurz berühren        -> Schläger bleibt stehen
// - Lange berühren       -> Schläger bewegt sich nach unten

SSD1306 display(OLED_ADDRESS, OLED_SDA, OLED_SCL);

// ------------------------------------------------------------
// Spiel-Konstanten
// ------------------------------------------------------------
const int PADDLE_X = 4;
const int PADDLE_W = 4;
const int PADDLE_H = 16;

const int AI_PADDLE_X = SCREEN_W - 8;
const int AI_PADDLE_W = 4;
const int AI_PADDLE_H = 16;

const int BALL_SIZE = 3;
const unsigned long LONG_TOUCH_MS = 350;
const unsigned long FRAME_MS = 45;

// ------------------------------------------------------------
// Spielzustand
// ------------------------------------------------------------
int playerY = 24;
int aiY = 24;

int ballX = 62;
int ballY = 32;
int ballVX = -3;
int ballVY = 2;

int playerScore = 0;
int aiScore = 0;

unsigned long lastFrame = 0;
unsigned long touchStartTime = 0;
bool touchWasPressed = false;

bool touchIstAktiv() {
  int pinWert = digitalRead(TOUCH_PIN);
  return pinWert == TOUCH_ACTIVE_STATE;
}

// ------------------------------------------------------------
// Wichtigste Idee dieser Übung:
// Aus einem Touch Sensor werden drei Bewegungsarten.
// ------------------------------------------------------------
int berechneBewegungAusTouch() {
  bool touch = touchIstAktiv();

  if (touch) {
    if (!touchWasPressed) {
      touchWasPressed = true;
      touchStartTime = millis();
    }

    unsigned long dauer = millis() - touchStartTime;

    if (dauer < LONG_TOUCH_MS) {
      return 0;   // kurzer Touch: stehen bleiben
    } else {
      return 1;   // langer Touch: nach unten
    }
  }

  touchWasPressed = false;
  return -1;      // nicht berührt: nach oben
}

void resetBall(int richtung) {
  ballX = SCREEN_W / 2;
  ballY = SCREEN_H / 2;
  ballVX = 3 * richtung;

  // LOESUNG TODO 1:
  // Der Ball soll nicht immer exakt gleich starten.
  // random(0, 2) liefert 0 oder 1. Daraus machen wir zufällig -2 oder +2.
  // So fliegt der Ball mal nach oben und mal nach unten.
  ballVY = random(0, 2) == 0 ? -2 : 2;
}

void updatePlayer() {
  int bewegung = berechneBewegungAusTouch();

  // LOESUNG TODO 2:
  // Die Geschwindigkeit ist bewusst 2.
  // Damit kann der Schüler den Schläger noch kontrollieren.
  // Bei 3 wird das Spiel schneller, aber auch unruhiger.
  int playerSpeed = 2;

  playerY = playerY + bewegung * playerSpeed;

  if (playerY < 12) playerY = 12;
  if (playerY > SCREEN_H - PADDLE_H) playerY = SCREEN_H - PADDLE_H;
}

void updateAI() {
  int mitteAI = aiY + AI_PADDLE_H / 2;

  // Der Computer-Schläger folgt dem Ball langsam.
  // Er ist absichtlich nicht perfekt, damit der Schüler gewinnen kann.
  if (ballY > mitteAI + 2) {
    aiY = aiY + 1;
  } else if (ballY < mitteAI - 2) {
    aiY = aiY - 1;
  }

  if (aiY < 12) aiY = 12;
  if (aiY > SCREEN_H - AI_PADDLE_H) aiY = SCREEN_H - AI_PADDLE_H;
}

void updateBall() {
  ballX = ballX + ballVX;
  ballY = ballY + ballVY;

  // Obere und untere Wand
  if (ballY <= 12 || ballY >= SCREEN_H - BALL_SIZE) {
    ballVY = ballVY * -1;
  }

  // Kollision mit Spieler-Schläger
  bool hitPlayerX = ballX <= PADDLE_X + PADDLE_W && ballX >= PADDLE_X;
  bool hitPlayerY = ballY + BALL_SIZE >= playerY && ballY <= playerY + PADDLE_H;

  if (hitPlayerX && hitPlayerY && ballVX < 0) {
    ballVX = ballVX * -1;

    // LOESUNG TODO 3:
    // Nach einem Treffer machen wir den Ball leicht schneller.
    // Weil ballVX nach dem Umdrehen positiv ist, können wir +1 addieren.
    // Damit es nicht unfair schnell wird, begrenzen wir den Wert auf 5.
    if (ballVX < 5) {
      ballVX = ballVX + 1;
    }
  }

  // Kollision mit Computer-Schläger
  bool hitAiX = ballX + BALL_SIZE >= AI_PADDLE_X && ballX <= AI_PADDLE_X + AI_PADDLE_W;
  bool hitAiY = ballY + BALL_SIZE >= aiY && ballY <= aiY + AI_PADDLE_H;

  if (hitAiX && hitAiY && ballVX > 0) {
    ballVX = ballVX * -1;
  }

  // Punkt für Computer
  if (ballX < 0) {
    aiScore++;
    resetBall(1);
  }

  // Punkt für Spieler
  if (ballX > SCREEN_W) {
    playerScore++;
    resetBall(-1);
  }
}

void drawCourt() {
  display.drawHorizontalLine(0, 11, SCREEN_W);

  // Mittellinie aus kleinen Strichen
  for (int y = 14; y < SCREEN_H; y += 8) {
    display.drawVerticalLine(SCREEN_W / 2, y, 4);
  }
}

void drawGame() {
  display.clear();
  display.setFont(ArialMT_Plain_10);

  display.drawString(0, 0, String(playerScore));
  display.drawString(58, 0, "PONG");
  display.drawString(116, 0, String(aiScore));

  drawCourt();

  display.fillRect(PADDLE_X, playerY, PADDLE_W, PADDLE_H);
  display.fillRect(AI_PADDLE_X, aiY, AI_PADDLE_W, AI_PADDLE_H);
  display.fillRect(ballX, ballY, BALL_SIZE, BALL_SIZE);

  // Kleine Hilfe unten: Was macht der Touch gerade?
  int bewegung = berechneBewegungAusTouch();
  if (bewegung < 0) {
    display.drawString(35, 54, "UP");
  } else if (bewegung == 0) {
    display.drawString(35, 54, "STOP");
  } else {
    display.drawString(35, 54, "DOWN");
  }

  display.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(TOUCH_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  display.init();
  display.clear();
  display.setFont(ArialMT_Plain_10);
  display.drawString(0, 0, "Pong Touch Control");
  display.drawString(0, 16, "Touch auf D1");
  display.drawString(0, 32, "Kurz=Stop Lang=Down");
  display.display();

  delay(1800);
  resetBall(-1);
}

void loop() {
  if (millis() - lastFrame < FRAME_MS) {
    return;
  }
  lastFrame = millis();

  updatePlayer();
  updateAI();
  updateBall();

  digitalWrite(LED_PIN, touchIstAktiv() ? HIGH : LOW);
  drawGame();
}
