#include <MCUFRIEND_kbv.h>
#include <Adafruit_GFX.h>

MCUFRIEND_kbv tft;

int x = 0;
int prevY = 180;
int phase = 0;
int period = 40;
int duty = 20;
int pulseCount = 0;

void setup() {
  Serial.begin(9600);
  uint16_t ID = tft.readID();
  tft.begin(ID);
  tft.setRotation(1); // HORIZONTAL
  tft.fillScreen(0x0000);

  tft.setTextColor(0xFFE0);
  tft.setTextSize(2);
  tft.setCursor(10, 5);
  tft.print("PWM Wave");

  tft.setTextColor(0x07FF);
  tft.setTextSize(1);
  tft.setCursor(10, 25);
  tft.print("Pin 46 -> A14 via 1K");

  for (int i = 0; i < 320; i += 20) {
    tft.drawFastVLine(i, 40, 180, 0x2104);
  }
  for (int i = 40; i < 220; i += 20) {
    tft.drawFastHLine(0, i, 320, 0x2104);
  }
  tft.drawFastHLine(0, 130, 320, 0x07E0);
}

void loop() {
  int y;
  if (phase < duty) y = 80; // HIGH
  else y = 180; // LOW

  // CLEAN DRAW - No slanted line
  if (y == prevY) {
    // Same level - draw horizontal only
    tft.drawFastHLine(x, y, 2, 0x07FF);
  } else {
    // Level changed - draw sharp vertical only
    tft.drawFastVLine(x, 80, 100, 0x07FF);
    tft.drawFastHLine(x, y, 2, 0x07FF);
  }

  prevY = y;
  x = x + 2;
  phase = phase + 2;

  if (phase >= period) {
    phase = 0;
    pulseCount++;
    if (pulseCount % 2 == 0) {
      duty = duty + 10;
      if (duty > 30) duty = 10;
    }
  }

  if (x >= 320) {
    x = 0;
    phase = 0;
    prevY = 180;
    delay(800);
    tft.fillRect(0, 40, 320, 180, 0x0000);
    for (int i = 0; i < 320; i += 20) {
      tft.drawFastVLine(i, 40, 180, 0x2104);
    }
    for (int i = 40; i < 220; i += 20) {
      tft.drawFastHLine(0, i, 320, 0x2104);
    }
    tft.drawFastHLine(0, 130, 320, 0x07E0);
  }
  delay(15);
}
