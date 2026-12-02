#include <MCUFRIEND_kbv.h>
#include <Adafruit_GFX.h>

MCUFRIEND_kbv tft;

int x = 0;
int prevY = 120;
int dir = 1;
int y = 60;

void setup() {
  Serial.begin(9600);
  uint16_t ID = tft.readID();
  tft.begin(ID);
  tft.setRotation(1); // Landscape
  tft.fillScreen(0x0000); // Black

  // Title
  tft.setTextColor(0xFFE0); // Yellow
  tft.setTextSize(2);
  tft.setCursor(10, 5);
  tft.print("Tech Trends-Triangle Wave");

  tft.setTextColor(0x07FF); // Cyan
  tft.setTextSize(1);
  tft.setCursor(10, 25);
  tft.print("Pin 46 -> A14 via 1K, NO Capacitor");

  // Grid
  for (int i = 0; i < 320; i += 20) {
    tft.drawFastVLine(i, 40, 180, 0x2104);
  }
  for (int i = 40; i < 220; i += 20) {
    tft.drawFastHLine(0, i, 320, 0x2104);
  }
  // Center line - Green
  tft.drawFastHLine(0, 130, 320, 0x07E0);
}

void loop() {
  // Make Triangle Wave - Up then Down
  y = y + (4 * dir);
  if (y >= 180) dir = -1; // Top, go down
  if (y <= 80) dir = 1;   // Bottom, go up

  // Draw Triangle in Cyan
  tft.drawLine(x, prevY, x + 2, y, 0x07FF);

  prevY = y;
  x = x + 2;

  // When reach end, clear and start again
  if (x >= 320) {
    x = 0;
    prevY = 120;
    y = 60;
    delay(500);
    // Clear only wave area
    tft.fillRect(0, 40, 320, 180, 0x0000);
    // Redraw grid + center line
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
