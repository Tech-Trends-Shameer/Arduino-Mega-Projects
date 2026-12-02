#include <MCUFRIEND_kbv.h>
#include <Adafruit_GFX.h>

MCUFRIEND_kbv tft;

#define BLACK 0x0000
#define GREEN 0x07E0
#define WHITE 0xFFFF
#define YELLOW 0xFFE0

int stepLevel = 0;
int x = 0;

void setup() {
  Serial.begin(9600);
  uint16_t ID = tft.readID();
  tft.begin(ID);
  tft.setRotation(1);
  tft.fillScreen(BLACK);

  tft.setTextSize(2);
  tft.setTextColor(YELLOW);
  tft.setCursor(10, 10);
  tft.print("STAIRCASE WAVE");
  tft.setTextColor(WHITE);
  tft.setCursor(10, 30);
  tft.print("0V  1V  2V  3V  4V");
  tft.setTextColor(GREEN);
  tft.setCursor(10, 200);
  tft.print("Arduino Mega + TFT");
}

void loop() {
  // 16 steps to fill full 320 width
  // Each step = 20 pixels wide, 16 * 20 = 320 = FULL SCREEN
  int y = 190 - (stepLevel * 8);

  // Draw horizontal line for this step
  tft.drawLine(x, y, x + 20, y, GREEN);

  // Draw vertical line to next step
  if (stepLevel < 15) {
    int nextY = 190 - ((stepLevel + 1) * 8);
    tft.drawLine(x + 20, y, x + 20, nextY, GREEN);
  }

  x = x + 20;
  stepLevel++;

  // When reach END of display, clear and restart
  if (stepLevel > 15 || x >= 320) {
    delay(1000);
    tft.fillRect(0, 50, 320, 140, BLACK);
    x = 0;
    stepLevel = 0;
  }
  delay(200);
}
