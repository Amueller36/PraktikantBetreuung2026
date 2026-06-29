#include <Arduino.h>
#include <SSD1306.h>
#include "config.h"

// ============================================================
// SHOWOFF-BRANCH: AUTOMATISCHES SPACE INVADERS
// ============================================================
// Dieser Branch ist KEINE Aufgabe fuer den Praktikanten.
// Er ist eine kleine Vorfuehrung: Das Spiel spielt sich selbst.
//
// Idee:
// - Das Raumschiff steht links.
// - Die Gegner stehen rechts und bewegen sich langsam.
// - Das Programm sucht automatisch einen lebenden Gegner.
// - Das Raumschiff bewegt sich zu diesem Gegner.
// - Sobald es gut zielt, schiesst es automatisch.
//
// Warum ist das interessant?
// Ein Spiel besteht aus vielen einfachen Regeln:
// Positionen speichern, Bewegung berechnen, Kollisionen pruefen,
// Punkte zaehlen und alles immer wieder neu zeichnen.

SSD1306 display(OLED_ADDRESS, OLED_SDA, OLED_SCL);

// ------------------------------------------------------------
// Spielfeld-Konstanten
// ------------------------------------------------------------
// Konstanten sind Werte, die sich waehrend des Programms nicht aendern.
// Dadurch kann man spaeter leichter an einer Stelle die Spielbalance aendern.
const int SHIP_X = 8;
const int SHIP_W = 9;
const int SHIP_H = 7;

const int BULLET_W = 3;
const int BULLET_H = 1;
const int BULLET_SPEED = 6;

const int ENEMY_W = 8;
const int ENEMY_H = 6;
const int ENEMY_COUNT = 8;

const int TOP_LIMIT = 13;
const int BOTTOM_LIMIT = SCREEN_H - SHIP_H - 1;

// ------------------------------------------------------------
// Spielzustand
// ------------------------------------------------------------
// Diese Variablen beschreiben, was gerade im Spiel passiert.
// Sie werden in jedem Frame veraendert.
int shipY = 30;

int bulletX = 0;
int bulletY = 0;
bool bulletActive = false;

int enemyX[ENEMY_COUNT];
int enemyY[ENEMY_COUNT];
bool enemyAlive[ENEMY_COUNT];

int enemyDirection = 1;
int score = 0;
int wave = 1;

// Zeitsteuerung mit millis() statt delay().
// So kann das Spiel gleichmaessig laufen.
unsigned long lastFrame = 0;
const unsigned long FRAME_MS = 55;

unsigned long lastAutoShot = 0;
const unsigned long AUTO_SHOT_MS = 240;

// ------------------------------------------------------------
// Gegner zuruecksetzen
// ------------------------------------------------------------
void resetEnemies() {
  // Die Gegner werden in zwei Reihen aufgebaut.
  // i % 4 ergibt die Spalte, i / 4 ergibt die Reihe.
  for (int i = 0; i < ENEMY_COUNT; i++) {
    int spalte = i % 4;
    int reihe = i / 4;

    enemyX[i] = 70 + spalte * 12;
    enemyY[i] = 16 + reihe * 11;
    enemyAlive[i] = true;
  }

  enemyDirection = 1;
}

void resetGame() {
  shipY = 30;
  bulletActive = false;
  score = 0;
  wave = 1;
  resetEnemies();
}

// ------------------------------------------------------------
// Pruefen, ob alle Gegner besiegt wurden
// ------------------------------------------------------------
bool alleGegnerBesiegt() {
  for (int i = 0; i < ENEMY_COUNT; i++) {
    if (enemyAlive[i]) {
      return false;
    }
  }
  return true;
}

// ------------------------------------------------------------
// Autopilot: Zielgegner suchen
// ------------------------------------------------------------
// Diese Funktion entscheidet, welchen Gegner das Raumschiff anpeilen soll.
// Rueckgabe:
// - Index des Gegners, z.B. 0, 1, 2, ...
// - oder -1, wenn kein Gegner mehr lebt
int findeZielGegner() {
  int besterGegner = -1;
  int kleinsterAbstand = 9999;

  for (int i = 0; i < ENEMY_COUNT; i++) {
    if (!enemyAlive[i]) {
      continue; // tote Gegner ueberspringen
    }

    int gegnerMitteY = enemyY[i] + ENEMY_H / 2;
    int schiffMitteY = shipY + SHIP_H / 2;
    int abstand = abs(gegnerMitteY - schiffMitteY);

    // Wir nehmen den Gegner, der der aktuellen Schiffshoehe am naechsten ist.
    // Dadurch muss der Autopilot nicht wild ueber den Bildschirm springen.
    if (abstand < kleinsterAbstand) {
      kleinsterAbstand = abstand;
      besterGegner = i;
    }
  }

  return besterGegner;
}

// ------------------------------------------------------------
// Autopilot: Raumschiff bewegen
// ------------------------------------------------------------
void updateShipAutopilot() {
  int ziel = findeZielGegner();

  if (ziel == -1) {
    return;
  }

  int zielY = enemyY[ziel] + ENEMY_H / 2;
  int schiffMitteY = shipY + SHIP_H / 2;

  // Wenn das Ziel hoeher ist, fliegt das Schiff nach oben.
  // Wenn das Ziel tiefer ist, fliegt das Schiff nach unten.
  // Eine kleine Toleranz verhindert Zittern.
  if (schiffMitteY < zielY - 1) {
    shipY += 2;
  } else if (schiffMitteY > zielY + 1) {
    shipY -= 2;
  }

  // Begrenzung: Das Schiff darf nicht aus dem Display verschwinden.
  if (shipY < TOP_LIMIT) shipY = TOP_LIMIT;
  if (shipY > BOTTOM_LIMIT) shipY = BOTTOM_LIMIT;
}

// ------------------------------------------------------------
// Automatisch schiessen
// ------------------------------------------------------------
void updateBulletAutopilot() {
  if (bulletActive) {
    bulletX += BULLET_SPEED;

    if (bulletX > SCREEN_W) {
      bulletActive = false;
    }
    return;
  }

  int ziel = findeZielGegner();
  if (ziel == -1) {
    return;
  }

  int zielY = enemyY[ziel] + ENEMY_H / 2;
  int schiffMitteY = shipY + SHIP_H / 2;
  bool gutGezielt = abs(zielY - schiffMitteY) <= 2;
  bool genugGewartet = millis() - lastAutoShot > AUTO_SHOT_MS;

  // Nur schiessen, wenn das Schiff ziemlich genau auf der Hoehe
  // des Gegners ist. Dadurch sieht es absichtlich "intelligent" aus.
  if (gutGezielt && genugGewartet) {
    bulletActive = true;
    bulletX = SHIP_X + SHIP_W + 1;
    bulletY = shipY + SHIP_H / 2;
    lastAutoShot = millis();
  }
}

// ------------------------------------------------------------
// Gegner bewegen
// ------------------------------------------------------------
void updateEnemies() {
  bool randBeruehrt = false;

  for (int i = 0; i < ENEMY_COUNT; i++) {
    if (!enemyAlive[i]) continue;

    enemyX[i] += enemyDirection;

    if (enemyX[i] < 46 || enemyX[i] > SCREEN_W - ENEMY_W - 2) {
      randBeruehrt = true;
    }
  }

  if (randBeruehrt) {
    enemyDirection *= -1;

    for (int i = 0; i < ENEMY_COUNT; i++) {
      enemyY[i] += 3;
    }
  }
}

// ------------------------------------------------------------
// Kollision zwischen Schuss und Gegner pruefen
// ------------------------------------------------------------
void checkCollisions() {
  if (!bulletActive) {
    return;
  }

  for (int i = 0; i < ENEMY_COUNT; i++) {
    if (!enemyAlive[i]) continue;

    bool hitX = bulletX + BULLET_W >= enemyX[i] && bulletX <= enemyX[i] + ENEMY_W;
    bool hitY = bulletY >= enemyY[i] && bulletY <= enemyY[i] + ENEMY_H;

    if (hitX && hitY) {
      enemyAlive[i] = false;
      bulletActive = false;
      score++;

      // Die LED blinkt ganz kurz bei einem Treffer.
      digitalWrite(LED_PIN, HIGH);
      delay(20);
      digitalWrite(LED_PIN, LOW);
      return;
    }
  }
}

void checkWave() {
  if (alleGegnerBesiegt()) {
    wave++;
    resetEnemies();
  }

  // Falls Gegner zu weit nach unten kommen, starten wir die Welle neu.
  // Das ist kein Game Over, weil es ein Showoff-Modus ist.
  for (int i = 0; i < ENEMY_COUNT; i++) {
    if (enemyAlive[i] && enemyY[i] > SCREEN_H - 8) {
      resetEnemies();
      return;
    }
  }
}

// ------------------------------------------------------------
// Zeichnen
// ------------------------------------------------------------
void drawShip() {
  // Kleines Raumschiff: links der Koerper, rechts die Spitze.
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
    display.setPixel(enemyX[i] + 5, enemyY[i] + 2);
    display.drawHorizontalLine(enemyX[i] + 2, enemyY[i] + 4, 4);
  }
}

void drawAutopilotLine() {
  int ziel = findeZielGegner();
  if (ziel == -1) return;

  int y = enemyY[ziel] + ENEMY_H / 2;

  // Gepunktete Ziel-Linie vom Schiff zum Gegner.
  // Das macht sichtbar, wohin der Autopilot gerade zielt.
  for (int x = SHIP_X + SHIP_W + 4; x < enemyX[ziel]; x += 5) {
    display.setPixel(x, y);
  }
}

void drawGame() {
  display.clear();
  display.setFont(ArialMT_Plain_10);

  display.drawString(0, 0, "AUTO INVADERS");
  display.drawString(82, 0, "S:" + String(score));
  display.drawString(110, 0, "W:" + String(wave));
  display.drawHorizontalLine(0, 11, SCREEN_W);

  drawAutopilotLine();
  drawShip();
  drawEnemies();

  if (bulletActive) {
    display.fillRect(bulletX, bulletY, BULLET_W, BULLET_H);
  }

  display.display();
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  display.init();
  display.clear();
  display.setFont(ArialMT_Plain_10);

  display.drawString(0, 0, "SHOWOFF");
  display.drawString(0, 16, "Auto Space Invaders");
  display.drawString(0, 32, "spielt sich selbst");
  display.display();

  delay(1800);
  resetGame();
}

void loop() {
  if (millis() - lastFrame < FRAME_MS) {
    return;
  }
  lastFrame = millis();

  updateShipAutopilot();
  updateBulletAutopilot();
  updateEnemies();
  checkCollisions();
  checkWave();
  drawGame();
}
