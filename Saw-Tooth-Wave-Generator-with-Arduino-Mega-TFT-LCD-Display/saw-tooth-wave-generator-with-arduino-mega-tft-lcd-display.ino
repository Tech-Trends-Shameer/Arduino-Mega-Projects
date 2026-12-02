#include <MCUFRIEND_kbv.h>
#include <Adafruit_GFX.h>

MCUFRIEND_kbv tft;

int x = 0;
int y = 210;
int prevY = 210;

void setup() {
  Serial.begin(9600);
  uint16_t ID = tft.readID();
  tft.begin(ID);
  tft.setRotation(1); // HORIZONTAL
  tft.fillScreen(0x0000);

  tft.setTextColor(0xFFE0);
  tft.setTextSize(2);
  tft.setCursor(10, 5);
  tft.print("Sawtooth Wave");

  tft.setTextColor(0x07FF);
  tft.setTextSize(1);
  tft.setCursor(10, 25);
  tft.print("Pin 46 -> A14 via 1K");

  // Grid for Horizontal - 320 wide, 240 tall
  for (int i = 0; i < 320; i += 20) {
    tft.drawFastVLine(i, 40, 180, 0x2104);
  }
  for (int i = 40; i < 220; i += 20) {
    tft.drawFastHLine(0, i, 320, 0x2104);
  }
  tft.drawFastHLine(0, 130, 320, 0x07E0);
}

void loop() {
  y = y - 3; // Slow up

  if (y <= 60) {
    // VERTICAL DROP - Same X, Top to Bottom - Like Reference Image
    tft.drawLine(x, y, x, 210, 0x07FF);
    y = 210;
    prevY = 210;
    x = x + 2;
    if (x >= 320) { x = 0; }
    return;
  }

  tft.drawLine(x, prevY, x + 2, y, 0x07FF);
  prevY = y;
  x = x + 2;

  if (x >= 320) {
    x = 0;
    y = 210;
    prevY = 210;
    delay(500);
    tft.fillRect(0, 40, 320, 180, 0x0000);
    for (int i = 0; i < 320; i += 20) {
      tft.drawFastVLine(i, 40, 180, 0x2104);
    }
    for (int i = 40; i < 220; i += 20) {
      tft.drawFastHLine(0, i, 320, 0x2104);
    }
    tft.drawFastHLine(0, 130, 320, 0x07E0);
  }
  delay(10);
}
