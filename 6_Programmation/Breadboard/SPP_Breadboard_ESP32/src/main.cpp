
#include <Arduino.h>
#include <TFT_eSPI.h>
#include "SdFat.h"

// ---------------- DISPLAY ----------------

TFT_eSPI tft = TFT_eSPI();

// ---------------- SD SOFTWARE SPI ----------------

#define SD_CS 27
#define SD_MISO 32
#define SD_MOSI 13
#define SD_SCK 14

SoftSpiDriver<SD_MISO, SD_MOSI, SD_SCK> softSpi;

#define SD_CONFIG SdSpiConfig( \
    SD_CS, DEDICATED_SPI, SD_SCK_MHZ(0), &softSpi)

// FAT16/FAT32 filesystem
SdFat32 sd;

File32 root;
File32 entry;
File32 textFile;

// ---------------- COLORS ----------------

#define BLACK TFT_BLACK
#define CYAN 0x07FF
#define GREEN 0x07E0
#define PURPLE 0xA81F
#define GREY 0x4208
#define WHITE TFT_WHITE
#define RED TFT_RED

// ---------------- DISPLAY FUNCTIONS ----------------

void header(const char *title)
{
  tft.fillScreen(BLACK);

  tft.setTextSize(2);
  tft.setTextColor(CYAN, BLACK);
  tft.setCursor(10, 8);
  tft.println("CYBERCORE");

  tft.setTextSize(1);
  tft.setTextColor(GREY, BLACK);
  tft.setCursor(11, 29);
  tft.println(title);

  tft.drawFastHLine(10, 42, 220, CYAN);
}

void showError(const char *message)
{
  header("SYSTEM ERROR");

  tft.setTextColor(RED, BLACK);
  tft.setCursor(10, 65);
  tft.println(message);

  while (true)
  {
    delay(1000);
  }
}

// ---------------- DIRECTORY BROWSER ----------------

void createReadme()
{

  Serial.println("Creating README.TXT...");

  File32 file;

  // Create or overwrite README.TXT
  if (!file.open("/README.TXT",
                 O_WRONLY | O_CREAT | O_TRUNC))
  {

    Serial.println("ERROR: Cannot create README!");
    return;
  }

  file.println("================================");
  file.println("       CYBERCORE SYSTEM");
  file.println("================================");
  file.println();

  file.println("Welcome to CYBERCORE!");
  file.println();

  file.println("SYSTEM INFORMATION");
  file.println("------------------");
  file.println("Processor: ESP32");
  file.println("Display: ST7789");
  file.println("Resolution: 240x240");
  file.println("Storage: Micro SD");
  file.println("Communication: SPI");
  file.println();

  file.println("HARDWARE STATUS");
  file.println("------------------");
  file.println("Display: ONLINE");
  file.println("SD Card: ONLINE");
  file.println("Software SPI: ACTIVE");
  file.println();

  file.println("SYSTEM VERSION: 1.0");
  file.println();
  file.println("CYBERCORE INITIALIZED.");
  file.println("Have a nice day!");

  file.close();

  Serial.println("README.TXT successfully created!");
}

void showDirectory()
{
  header("SD CARD CONTENTS");

  if (!root.open("/"))
  {
    showError("Cannot open root!");
  }

  tft.setTextSize(1);

  int y = 52;
  int count = 0;

  while (entry.openNext(&root, O_RDONLY))
  {

    if (y > 208)
    {
      entry.close();
      break;
    }

    char filename[64];

    entry.getName(filename, sizeof(filename));

    tft.setCursor(12, y);

    if (entry.isDir())
    {
      tft.setTextColor(PURPLE, BLACK);
      tft.print("[DIR] ");
    }
    else
    {
      tft.setTextColor(GREEN, BLACK);
      tft.print("[FILE] ");
    }

    tft.setTextColor(WHITE, BLACK);
    tft.print(filename);

    if (!entry.isDir())
    {
      tft.setTextColor(GREY, BLACK);
      tft.setCursor(12, y + 10);
      tft.print(entry.fileSize());
      tft.print(" bytes");
      y += 27;
    }
    else
    {
      y += 17;
    }

    entry.close();
    count++;
  }

  root.close();

  tft.drawFastHLine(10, 222, 220, CYAN);

  tft.setTextColor(CYAN, BLACK);
  tft.setCursor(12, 228);
  tft.print("FILES: ");
  tft.print(count);

  delay(4000);
}

// ---------------- TEXT FILE READER ----------------

void displayTextFile(const char *path)
{

  header("FILE READER");

  if (!textFile.open(path, O_RDONLY))
  {
    showError("Cannot open README.TXT");
  }

  tft.setTextSize(1);
  tft.setTextColor(WHITE, BLACK);

  const int MAX_COLS = 36;
  const int MAX_ROWS = 16;

  char line[MAX_COLS + 1];

  int col = 0;
  int row = 0;

  auto printLine = [&]()
  {
    line[col] = '\0';

    tft.setCursor(8, 48 + row * 10);
    tft.print(line);

    col = 0;
    row++;

    if (row >= MAX_ROWS)
    {
      delay(3000);

      tft.fillRect(0, 44, 240, 184, BLACK);

      row = 0;
    }
  };

  while (textFile.available())
  {

    char c = textFile.read();

    if (c == '\r')
    {
      continue;
    }

    if (c == '\n')
    {
      printLine();
      continue;
    }

    line[col++] = c;

    if (col >= MAX_COLS)
    {
      printLine();
    }
  }

  if (col > 0)
  {
    printLine();
  }

  textFile.close();

  delay(3000);
}

// ---------------- SETUP ----------------

void setup()
{

  Serial.begin(115200);

  // Initialize display
  tft.init();
  tft.setRotation(0);
  tft.fillScreen(BLACK);

  header("INITIALIZING...");

  tft.setTextColor(GREEN, BLACK);
  tft.setCursor(10, 65);
  tft.println("DISPLAY ONLINE");

  // Initialize SD card
  pinMode(SD_CS, OUTPUT);
  digitalWrite(SD_CS, HIGH);

  delay(100);

  if (!sd.begin(SD_CONFIG))
  {
    showError("SD INIT FAILED!");
  }
  // Create README
  createReadme();

  // Now browse the SD card
  showDirectory();

  // Read README
  displayTextFile("/README.TXT");

  Serial.println("SD CARD ONLINE");

  header("SYSTEM READY");

  tft.setTextColor(GREEN, BLACK);
  tft.setCursor(10, 70);
  tft.println("SD READ COMPLETE");

  tft.setTextColor(CYAN, BLACK);
  tft.setCursor(10, 100);
  tft.println("CYBERCORE ONLINE");
}

// ---------------- LOOP ----------------

void loop()
{
  // Ready for interactive file browser
}
