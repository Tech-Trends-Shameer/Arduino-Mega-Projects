#include <MCUFRIEND_kbv.h>
#include <Adafruit_GFX.h>

MCUFRIEND_kbv tft;

#define BLACK 0x0000
#define GREEN 0x07E0
#define WHITE 0xFFFF
#define YELLOW 0xFFE0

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
  tft.print("RAMP WAVE");
  tft.setTextColor(WHITE);
  tft.setCursor(10, 30);
  tft.print("Sudden Rise, Slow Fall");
  tft.setTextColor(GREEN);
  tft.setCursor(10, 200);
  tft.print("Arduino Mega + TFT");
}

void loop() {
  // ONE RAMP = 80 pixels
  for (int i = 0; i < 80; i++) {

    if (i == 0) {
      // SUDDEN RISE - Draw CLEAN vertical line, no diagonal
      tft.drawLine(x, 180, x, 60, GREEN);
    } else {
      // SLOW FALL - Draw small clean segment
      int y1 = map(i-1, 0, 80, 60, 180);
      int y2 = map(i, 0, 80, 60, 180);
      tft.drawLine(x-1, y1, x, y2, GREEN);
    }

    x++;

    if (x >= 320) {
      delay(1200);
      tft.fillRect(0, 50, 320, 140, BLACK);
      x = 0;
      break;
    }
    delay(12);
  }
}
