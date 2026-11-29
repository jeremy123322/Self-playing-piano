
#include <Arduino.h>
#include <TFT_eSPI.h>
#include <math.h>

TFT_eSPI tft = TFT_eSPI();

#define BLACK TFT_BLACK
#define CYAN 0x07FF
#define GREEN 0x07E0
#define PURPLE 0xA81F
#define BLUE 0x039F
#define WHITE TFT_WHITE
#define GREY 0x4208
#define ORANGE 0xFD20

float radarAngle = 0;
float wavePhase = 0;

unsigned long lastStats = 0;
unsigned long startTime;

const int radarX = 65;
const int radarY = 116;
const int radarR = 43;

struct Target
{
  float angle;
  float distance;
};

Target targets[5];

void drawHeader()
{
  tft.fillScreen(BLACK);

  tft.setTextColor(CYAN, BLACK);
  tft.setTextSize(2);
  tft.setCursor(10, 8);
  tft.print("CYBERCORE");

  tft.setTextSize(1);
  tft.setTextColor(GREY, BLACK);
  tft.setCursor(11, 28);
  tft.print("ESP32 SYSTEM MONITOR");

  tft.drawFastHLine(10, 42, 220, CYAN);

  tft.drawRoundRect(8, 50, 114, 126, 7, CYAN);
  tft.drawRoundRect(127, 50, 105, 126, 7, PURPLE);

  tft.setTextColor(CYAN, BLACK);
  tft.setCursor(16, 56);
  tft.print("RADAR");

  tft.setTextColor(PURPLE, BLACK);
  tft.setCursor(136, 56);
  tft.print("SYSTEM");

  tft.drawRoundRect(8, 183, 224, 43, 6, BLUE);

  tft.setTextColor(BLUE, BLACK);
  tft.setCursor(16, 188);
  tft.print("SIGNAL ANALYSIS");

  tft.drawFastHLine(10, 231, 220, CYAN);

  tft.setTextColor(GREY, BLACK);
  tft.setCursor(12, 234);
  tft.print("CORE 01");

  tft.setTextColor(GREEN, BLACK);
  tft.setCursor(173, 234);
  tft.print("ONLINE");
}

void initTargets()
{
  for (int i = 0; i < 5; i++)
  {
    targets[i].angle = random(0, 360);
    targets[i].distance = random(15, 90) / 100.0;
  }
}

void drawRadar()
{
  tft.fillRect(12, 70, 107, 103, BLACK);

  tft.drawCircle(radarX, radarY, radarR, GREEN);
  tft.drawCircle(radarX, radarY, radarR * 0.66, GREY);
  tft.drawCircle(radarX, radarY, radarR * 0.33, GREY);

  tft.drawFastHLine(radarX - radarR, radarY,
                    radarR * 2, GREY);

  tft.drawFastVLine(radarX, radarY - radarR,
                    radarR * 2, GREY);

  float a = radarAngle * PI / 180.0;

  int sx = radarX + cos(a) * radarR;
  int sy = radarY + sin(a) * radarR;

  tft.drawLine(radarX, radarY, sx, sy, CYAN);
  tft.fillCircle(radarX, radarY, 3, CYAN);

  for (int i = 0; i < 5; i++)
  {
    float ta = targets[i].angle * PI / 180.0;

    int tx = radarX +
             cos(ta) * radarR * targets[i].distance;

    int ty = radarY +
             sin(ta) * radarR * targets[i].distance;

    tft.fillCircle(tx, ty, 2, GREEN);
  }

  radarAngle += 3;

  if (radarAngle >= 360)
  {
    radarAngle = 0;
    initTargets();
  }
}

void drawStats()
{
  uint32_t freeMem = ESP.getFreeHeap();
  uint32_t uptime = (millis() - startTime) / 1000;

  tft.fillRect(133, 75, 93, 92, BLACK);

  tft.setTextSize(1);

  tft.setTextColor(WHITE, BLACK);
  tft.setCursor(136, 80);
  tft.print("FREE HEAP");

  tft.setTextColor(CYAN, BLACK);
  tft.setCursor(136, 94);
  tft.print(freeMem / 1024);
  tft.print(" KB");

  tft.setTextColor(WHITE, BLACK);
  tft.setCursor(136, 114);
  tft.print("UPTIME");

  tft.setTextColor(GREEN, BLACK);
  tft.setCursor(136, 128);
  tft.print(uptime);
  tft.print(" SEC");

  tft.setTextColor(WHITE, BLACK);
  tft.setCursor(136, 149);
  tft.print("CPU");

  tft.setTextColor(ORANGE, BLACK);
  tft.setCursor(160, 149);
  tft.print(ESP.getCpuFreqMHz());
  tft.print(" MHz");
}

void drawWaveform()
{
  tft.fillRect(14, 201, 212, 19, BLACK);

  for (int x = 18; x < 225; x += 20)
  {
    tft.drawFastVLine(x, 202, 16, GREY);
  }

  for (int x = 0; x < 195; x++)
  {
    float y1 = sin((x + wavePhase) * 0.09) * 6;
    float y2 = sin((x + wavePhase) * 0.035) * 3;

    int y = 211 + y1 + y2;

    int nextY = 211 +
                sin((x + 1 + wavePhase) * 0.09) * 6 +
                sin((x + 1 + wavePhase) * 0.035) * 3;

    tft.drawLine(18 + x, y, 19 + x, nextY, CYAN);
  }

  wavePhase += 2;
}

void setup()
{
  Serial.begin(115200);

  tft.init();
  tft.setRotation(0);
  tft.fillScreen(BLACK);

  randomSeed(analogRead(34));

  startTime = millis();

  initTargets();
  drawHeader();

  Serial.println("CYBERCORE ONLINE");
}

void loop()
{
  drawRadar();
  drawWaveform();

  if (millis() - lastStats > 500)
  {
    drawStats();
    lastStats = millis();
  }

  delay(35);
}
