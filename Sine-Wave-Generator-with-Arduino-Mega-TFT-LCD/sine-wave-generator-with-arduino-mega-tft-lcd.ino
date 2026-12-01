// Tech Trends - Pin 46 + A14 - Perfect Math Sine - FINAL
#include <Adafruit_GFX.h>
#include <MCUFRIEND_kbv.h>
#include <math.h>
MCUFRIEND_kbv tft;
#define BLACK 0x0000
#define GREEN 0x07E0
#define YELLOW 0xFFE0
#define WHITE 0xFFFF
#define CYAN 0x07FF
#define DARKGREY 0x4208
#define SINE_IN A14
#define SINE_OUT 46
uint8_t sineTable[100];

void drawGrid() {
  tft.fillRect(0, 40, 320, 200, BLACK);
  for (int y = 40; y <= 240; y += 25) tft.drawLine(0, y, 320, y, DARKGREY);
  for (int x = 0; x <= 320; x += 32) tft.drawLine(x, 40, x, 240, DARKGREY);
  tft.drawLine(0, 140, 320, 140, GREEN);
}

void setup() {
  // Generate PERFECT sine - no flats, no W
  for (int i = 0; i < 100; i++) {
    float angle = 2.0 * PI * i / 100.0;
    sineTable[i] = (uint8_t)(127.5 + 127.5 * sin(angle));
  }
  pinMode(SINE_OUT, OUTPUT);
  uint16_t ID = tft.readID();
  if (ID == 0xD3D3) ID = 0x9486;
  tft.begin(ID);
  tft.setRotation(1);
  tft.fillScreen(BLACK);
  tft.setTextSize(2);
  tft.setTextColor(YELLOW, BLACK);
  tft.setCursor(5, 5);
  tft.print("Tech Trends - Sine Wave");
  tft.setTextSize(1);
  tft.setTextColor(WHITE, BLACK);
  tft.setCursor(5, 25);
  tft.print("Pin 46 -[10k]- A14 + 100uF");
  drawGrid();
}

void loop() {
  int prevX = -1;
  int prevY = -1;
  for (int x = 0; x < 320; x++) {
    int idx = (x * 100) / 320; // 1 cycle per screen
    analogWrite(SINE_OUT, sineTable[idx]);
    delay(60);
    // Average 10x to kill PWM ripple - this removes the W
    long sum = 0;
    for (int k = 0; k < 10; k++) sum += analogRead(SINE_IN);
    int val = sum / 10;
    int y = 240 - map(val, 0, 1023, 0, 200);
    y = constrain(y, 40, 240);
    if (prevX >= 0) tft.drawLine(prevX, prevY, x, y, CYAN);
    prevX = x;
    prevY = y;
  }
  delay(1000); // Hold full wave for 1 sec so you can photo it cleanly
  drawGrid();
}
