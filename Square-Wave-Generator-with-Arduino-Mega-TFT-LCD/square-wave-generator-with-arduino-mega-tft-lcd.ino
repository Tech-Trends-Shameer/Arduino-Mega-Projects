// Tech Trends - Pin 46 + A14 - Square Wave - Bottom Fixed
#include <Adafruit_GFX.h>
#include <MCUFRIEND_kbv.h>
MCUFRIEND_kbv tft;
#define BLACK 0x0000
#define GREEN 0x07E0
#define YELLOW 0xFFE0
#define WHITE 0xFFFF
#define CYAN 0x07FF
#define DARKGREY 0x4208
#define SQUARE_IN A14
#define SQUARE_OUT 46

void drawGrid() {
  tft.fillRect(0, 40, 320, 200, BLACK);
  for (int y = 40; y <= 240; y += 25) tft.drawLine(0, y, 320, y, DARKGREY);
  for (int x = 0; x <= 320; x += 32) tft.drawLine(x, 40, x, 240, DARKGREY);
  tft.drawLine(0, 140, 320, 140, GREEN);
}

void setup() {
  pinMode(SQUARE_OUT, OUTPUT);
  uint16_t ID = tft.readID();
  if (ID == 0xD3D3) ID = 0x9486;
  tft.begin(ID);
  tft.setRotation(1);
  tft.fillScreen(BLACK);
  tft.setTextSize(2);
  tft.setTextColor(YELLOW, BLACK);
  tft.setCursor(5, 5);
  tft.print("Tech Trends - Square Wave");
  tft.setTextSize(1);
  tft.setTextColor(WHITE, BLACK);
  tft.setCursor(5, 25);
  tft.print("Pin 46 -> A14 via 1k, NO Capacitor");
  drawGrid();
}

void loop() {
  int prevX = -1;
  int prevY = -1;
  for (int x = 0; x < 320; x++) {
    int phase = x % 160;
    if (phase < 80) digitalWrite(SQUARE_OUT, HIGH);
    else digitalWrite(SQUARE_OUT, LOW);

    int val = analogRead(SQUARE_IN);
    // FIXED: 220 to 60, not 240 to 40 - leaves margin
    int y = 220 - map(val, 0, 1023, 0, 160);
    y = constrain(y, 40, 240);

    if (prevX >= 0) tft.drawLine(prevX, prevY, x, y, CYAN);
    prevX = x;
    prevY = y;
  }
  delay(1000);
  drawGrid();
}
