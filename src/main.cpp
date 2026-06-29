#include <Arduino.h>
#include <SSD1306.h>
#include "config.h"

// ============================================================
// BRANCH 07: SPACE INVADERS SHOWOFF
// ============================================================
// Ziel:
// Ein kleines Space-Invaders-Spiel auf dem OLED Display.
// Dies ist der Lösungsbranch zum Showoff-Spiel.
// Die ehemaligen TODO-Stellen sind fertig implementiert und erklärt.
//
// Steuerung mit NUR EINEM Touch Sensor auf D1:
// - Nicht berühren       -> Raumschiff fliegt nach oben
// - Kurz berühren        -> Raumschiff bleibt stehen
// - Lange berühren       -> Raumschiff fliegt nach unten
//
// Das ist absichtlich etwas ungewohnt, aber cool: Ein einzelner Sensor
// steuert drei Zustände.

SSD1306 display(OLED_ADDRESS, OLED_SDA, OLED_SCL);

// ------------------------------------------------------------
// Spielfeld-Konstanten
// ------------------------------------------------------------
// const bedeutet: Dieser Wert bleibt während des Programms gleich.
const int SHIP_X = 8;
const int SHIP_W = 9;
const int SHIP_H = 7;

const int BULLET_W = 3;
const int BULLET_H = 1;

const int ENEMY_W = 7;
const int ENEMY_H = 5;
const int ENEMY_COUNT = 5;

// Nach so vielen Millisekunden gilt Touch als "lange gedrückt".
const unsigned long LONG_TOUCH_MS = 350;

// ------------------------------------------------------------
// Spielzustand
// ------------------------------------------------------------
// Diese Variablen ändern sich im Spiel ständig.
int shipY = 30;

int bulletX = 0;
int bulletY = 0;
bool bulletActive = false;

int enemyX[ENEMY_COUNT];
int enemyY[ENEMY_COUNT];
bool enemyAlive[ENEMY_COUNT];

int enemyDirection = 1;       // 1 = nach rechts, -1 = nach links
int score = 0;
int lives = 3;
bool gameOver = false;

// Zeitmessung ohne delay(): Dadurch bleibt das Spiel flüssiger.
unsigned long lastFrame = 0;
const unsigned long FRAME_MS = 60;

unsigned long touchStartTime = 0;
bool touchWasPressed = false;

// ------------------------------------------------------------
// Hilfsfunktion: Touch Sensor lesen
// ------------------------------------------------------------
bool touchIstAktiv() {
  int pinWert = digitalRead(TOUCH_PIN);
  return pinWert == TOUCH_ACTIVE_STATE;
}

// ------------------------------------------------------------
// Hilfsfunktion: Aus Touch wird Bewegung
// ------------------------------------------------------------
// Rückgabe-Wert:
// -1 bedeutet: nach oben bewegen
//  0 bedeutet: stehen bleiben
//  1 bedeutet: nach unten bewegen
int berechneBewegungAusTouch() {
  bool touch = touchIstAktiv();

  if (touch) {
    // Wenn Touch gerade neu begonnen hat, merken wir uns die Startzeit.
    if (!touchWasPressed) {
      touchWasPressed = true;
      touchStartTime = millis();
    }

    unsigned long dauer = millis() - touchStartTime;

    if (dauer < LONG_TOUCH_MS) {
      return 0;   // kurz berührt: stehen bleiben
    } else {
      return 1;   // länger gehalten: nach unten
    }
  }

  // Wenn nicht berührt wird, setzen wir den Touch-Zustand zurück.
  touchWasPressed = false;
  return -1;      // nicht berührt: nach oben
}

void resetEnemies() {
  for (int i = 0; i < ENEMY_COUNT; i++) {
    enemyX[i] = 66 + i * 11;
    enemyY[i] = 14;
    enemyAlive[i] = true;
  }
  enemyDirection = 1;
}

void resetGame() {
  shipY = 30;
  bulletActive = false;
  score = 0;
  lives = 3;
  gameOver = false;
  resetEnemies();
}

bool alleGegnerBesiegt() {
  for (int i = 0; i < ENEMY_COUNT; i++) {
    if (enemyAlive[i]) {
      return false;
    }
  }
  return true;
}

void updateShip() {
  int bewegung = berechneBewegungAusTouch();

  // LOESUNG TODO 1:
  // Die Geschwindigkeit bestimmt, wie viele Pixel das Schiff pro Frame wandert.
  // 3 ist ein guter Kompromiss: schneller als 2, aber noch kontrollierbar.
  // Wenn der Schüler es schwerer machen will, kann er hier 4 testen.
  int shipSpeed = 3;

  shipY = shipY + bewegung * shipSpeed;

  // Damit das Schiff nicht aus dem Bildschirm fliegt.
  if (shipY < 12) shipY = 12;
  if (shipY > SCREEN_H - SHIP_H - 1) shipY = SCREEN_H - SHIP_H - 1;
}

void updateBullet() {
  if (!bulletActive) {
    // Das Spiel schießt automatisch, damit der Schüler sich auf Bewegung
    // und Code-Lesen konzentrieren kann.
    bulletActive = true;
    bulletX = SHIP_X + SHIP_W + 1;
    bulletY = shipY + SHIP_H / 2;
  } else {
    // LOESUNG TODO 2:
    // Die Kugel bewegt sich nach rechts.
    // +5 bedeutet: In jedem Frame springt sie 5 Pixel weiter.
    // Das macht Treffer etwas leichter, weil die Kugel schnell bei den Gegnern ist.
    bulletX = bulletX + 5;

    if (bulletX > SCREEN_W) {
      bulletActive = false;
    }
  }
}

void updateEnemies() {
  bool randBeruehrt = false;

  for (int i = 0; i < ENEMY_COUNT; i++) {
    if (!enemyAlive[i]) continue;

    enemyX[i] = enemyX[i] + enemyDirection;

    if (enemyX[i] < 45 || enemyX[i] > SCREEN_W - ENEMY_W - 1) {
      randBeruehrt = true;
    }
  }

  if (randBeruehrt) {
    enemyDirection = enemyDirection * -1;

    for (int i = 0; i < ENEMY_COUNT; i++) {
      enemyY[i] = enemyY[i] + 4;
    }
  }
}

void checkCollisions() {
  if (!bulletActive) return;

  for (int i = 0; i < ENEMY_COUNT; i++) {
    if (!enemyAlive[i]) continue;

    bool hitX = bulletX >= enemyX[i] && bulletX <= enemyX[i] + ENEMY_W;
    bool hitY = bulletY >= enemyY[i] && bulletY <= enemyY[i] + ENEMY_H;

    if (hitX && hitY) {
      enemyAlive[i] = false;
      bulletActive = false;
      score++;
    }
  }
}

void checkEnemyDanger() {
  for (int i = 0; i < ENEMY_COUNT; i++) {
    if (!enemyAlive[i]) continue;

    if (enemyY[i] > SCREEN_H - 12) {
      lives--;
      resetEnemies();

      if (lives <= 0) {
        gameOver = true;
      }
      return;
    }
  }

  if (alleGegnerBesiegt()) {
    resetEnemies();
  }
}

void drawShip() {
  // Einfaches Raumschiff: Spitze rechts, Körper links.
  display.fillRect(SHIP_X, shipY + 2, 5, 3);
  display.drawHorizontalLine(SHIP_X + 4, shipY, 3);
  display.drawHorizontalLine(SHIP_X + 4, shipY + 6, 3);
  display.fillRect(SHIP_X + 6, shipY + 2, 3, 3);
}

void drawEnemies() {
  for (int i = 0; i < ENEMY_COUNT; i++) {
    if (!enemyAlive[i]) continue;

    display.drawRect(enemyX[i], enemyY[i], ENEMY_W, ENEMY_H);
    display.setPixel(enemyX[i] + 2, enemyY[i] + 2);
    display.setPixel(enemyX[i] + 4, enemyY[i] + 2);
  }
}

void drawGame() {
  display.clear();
  display.setFont(ArialMT_Plain_10);

  display.drawString(0, 0, "S:" + String(score));
  display.drawString(44, 0, "L:" + String(lives));
  display.drawString(82, 0, touchIstAktiv() ? "T:1" : "T:0");
  display.drawHorizontalLine(0, 11, SCREEN_W);

  drawShip();
  drawEnemies();

  if (bulletActive) {
    display.fillRect(bulletX, bulletY, BULLET_W, BULLET_H);
  }

  if (gameOver) {
    display.fillRect(18, 24, 92, 18);
    display.setColor(BLACK);
    display.drawString(31, 27, "GAME OVER");
    display.setColor(WHITE);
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
  display.drawString(0, 0, "Space Invaders");
  display.drawString(0, 16, "Touch auf D1");
  display.drawString(0, 32, "Kurz=Stop Lang=Down");
  display.display();

  delay(1800);
  resetGame();
}

void loop() {
  if (millis() - lastFrame < FRAME_MS) {
    return;
  }
  lastFrame = millis();

  if (gameOver) {
    drawGame();

    // Lange berühren startet das Spiel neu.
    if (touchIstAktiv() && millis() - touchStartTime > 1000) {
      resetGame();
    }
    return;
  }

  updateShip();
  updateBullet();
  updateEnemies();
  checkCollisions();
  checkEnemyDanger();

  digitalWrite(LED_PIN, touchIstAktiv() ? HIGH : LOW);
  drawGame();
}
