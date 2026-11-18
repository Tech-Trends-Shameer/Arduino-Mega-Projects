#include <Adafruit_GFX.h>
#include <MCUFRIEND_kbv.h>
#include "DHT.h"

MCUFRIEND_kbv tft;

#define DHTPIN 22      // Moved to Pin 22 to avoid I2C pin conflicts
#define DHTTYPE DHT22 
DHT dht(DHTPIN, DHTTYPE);

#define BLACK   0x0000
#define BLUE    0x001F
#define RED     0xF800
#define GREEN   0x07E0
#define CYAN    0x07FF
#define MAGENTA 0xF81F
#define YELLOW  0xFFE0
#define WHITE   0xFFFF

float temp = 0;
float hum = 0;
float pretemp = 0;
float prehum = 0;

void setup(void)
{
    Serial.begin(115200);
    dht.begin();
    
    uint16_t ID = tft.readID();
    if (ID == 0xD3D3) ID = 0x9486; 
    tft.begin(ID);
    tft.setRotation(1);
    tft.fillScreen(BLACK);
    
    tft.setTextSize(2);
    tft.setCursor(15, 240);
    tft.setTextColor(GREEN, BLACK);
    tft.print("Tech Trends");
    delay(2000);
    tft.fillScreen(BLACK);

    // Draw static labels
    tft.setTextColor(GREEN, BLACK);
    tft.setCursor(55, 180);
    tft.print("0");
    tft.setCursor(85, 180);
    tft.print("50");
    tft.setCursor(55, 120);
    tft.print("TEMP");
    
    tft.setTextColor(WHITE, BLACK);
    tft.setCursor(215, 180);
    tft.print("0");
    tft.setCursor(237, 180);
    tft.print("100");
    tft.setCursor(193, 120);
    tft.print("Humidity");
    
    tft.setCursor(30, 5);
    tft.setTextColor(YELLOW, BLACK);
    tft.print("Temperature & Humidity");
    tft.setCursor(120, 25);
    tft.print("Monitor");
    tft.setTextColor(WHITE, BLACK);
}

void loop(void)
{
    // 1. Read sensor FIRST
    hum = dht.readHumidity();
    temp = dht.readTemperature();

    if (isnan(hum) || isnan(temp)) 
    {
        Serial.println(F("Failed to read from DHT sensor! Check wiring/pull-up resistor."));
        delay(2000);
        return; // Skip updating gauges with bad data
    }

    Serial.println("TEMP: " + String(temp) + " C");    
    Serial.println("Hum: " + String(hum) + " %\n");    

    // 2. Update numerical display
    tft.fillRect(55, 150, 60, 20, BLACK);
    tft.fillRect(212, 150, 60, 20, BLACK);
    tft.setCursor(55, 150);
    tft.print(temp, 1);
    tft.setCursor(212, 150);
    tft.print(hum, 1);

    // 3. Update Temperature Gauge
    float startTemp = map(pretemp, 0, 50, 0, 300);
    float endTemp = map(temp, 0, 50, 0, 300);
    
    for (float i = startTemp; i <= endTemp; i += 0.5)
    {
        float offset = i - 150;
        float angle = (offset / 57.2958) - 1.57; 
        float x1 = 80 + cos(angle) * 55;
        float y1 = 130 + sin(angle) * 55;
        float x2 = 80 + cos(angle) * 75;
        float y2 = 130 + sin(angle) * 75;
        tft.drawLine(x1, y1, x2, y2, GREEN);
    }
    for (float i = startTemp; i >= endTemp; i -= 0.5)
    {
        float offset = i - 150;
        float angle = (offset / 57.2958) - 1.57; 
        float x1 = 80 + cos(angle) * 55;
        float y1 = 130 + sin(angle) * 55;
        float x2 = 80 + cos(angle) * 75;
        float y2 = 130 + sin(angle) * 75;
        tft.drawLine(x1, y1, x2, y2, BLACK);
    }

    // 4. Update Humidity Gauge
    float startHum = map(prehum, 0, 100, 0, 300);
    float endHum = map(hum, 0, 100, 0, 300);
    
    for (float i = startHum; i <= endHum; i += 0.5)
    {
        float offset = i - 150;
        float angle = (offset / 57.2958) - 1.57; 
        float x1 = 80 + cos(angle) * 55;
        float y1 = 130 + sin(angle) * 55;
        float x2 = 80 + cos(angle) * 75;
        float y2 = 130 + sin(angle) * 75;
        tft.drawLine(x1 + 160, y1, x2 + 160, y2, MAGENTA);
    }
    for (float i = startHum; i >= endHum; i -= 0.5)
    {
        float offset = i - 150;
        float angle = (offset / 57.2958) - 1.57; 
        float x1 = 80 + cos(angle) * 55;
        float y1 = 130 + sin(angle) * 55;
        float x2 = 80 + cos(angle) * 75;
        float y2 = 130 + sin(angle) * 75;
        tft.drawLine(x1 + 160, y1, x2 + 160, y2, BLACK);
    }

    pretemp = temp;
    prehum = hum;

    // DHT22 requires at least 2 seconds between readings
    delay(2000); 
}
