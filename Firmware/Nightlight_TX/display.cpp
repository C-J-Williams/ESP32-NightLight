#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>
#include "config.h"
#include "display.h"
#include "icons.h"
#include "protocol.h"

static Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);

static const int SCREEN_W = 240;

void displayBegin() {
  SPI.begin(TFT_SCLK, TFT_MISO, TFT_MOSI);
  tft.init(240, 320);
  tft.setRotation(2);
  tft.fillScreen(ST77XX_BLACK);
}

// ---- Menu ----
void drawIcon(int index, bool selected) {
  if (index < 0 || index > 11) return;
  int x = 12 + (index % 3) * 76;
  int y = 46 + (index / 3) * 70;
  tft.drawRGBBitmap(x, y, selected ? icons_selected[index] : icons_normal[index], 64, 64);
}

void drawMenu(int selected) {
  tft.fillScreen(ST77XX_BLACK);
  tft.drawRGBBitmap(20, 0, heading, 200, 39);
  for (int i = 0; i < 12; i++) drawIcon(i, i == selected);
}

// ---- Tick and cross ----
void clearMark() {
  tft.fillRect(220, 0, 20, 39, ST77XX_BLACK);
}

void drawTick() {
  clearMark();
  for (int i = 0; i < 3; i++) {
    tft.drawLine(222, 18 + i, 227, 23 + i, ST77XX_GREEN);
    tft.drawLine(227, 23 + i, 237, 11 + i, ST77XX_GREEN);
  }
}

void drawCross() {
  clearMark();
  for (int i = 0; i < 3; i++) {
    tft.drawLine(223, 11 + i, 236, 24 + i, ST77XX_RED);
    tft.drawLine(223, 24 + i, 236, 11 + i, ST77XX_RED);
  }
}

// ---- Sleep and brightness screens ----
static void centreText(const char *text, int y, int size, uint16_t colour) {
  int width = strlen(text) * 6 * size;   // Each letter is 6 dots wide
  tft.setTextSize(size);
  tft.setTextColor(colour);
  tft.setCursor((SCREEN_W - width) / 2, y);
  tft.print(text);
}

void drawPickerValue(const char *value, const char *unit) {
  tft.fillRect(0, 90, SCREEN_W, 110, ST77XX_BLACK);
  centreText(value, 95, strlen(value) > 4 ? 5 : 8, ST77XX_YELLOW);
  centreText(unit, 175, 3, ST77XX_YELLOW);
}

void drawPicker(const char *title, const char *value, const char *unit, const char *pressHint) {
  tft.fillScreen(ST77XX_BLACK);
  centreText(title, 25, 3, ST77XX_CYAN);
  drawPickerValue(value, unit);
  centreText("Turn to choose", 230, 2, ST77XX_WHITE);
  centreText(pressHint, 255, 2, ST77XX_WHITE);
  centreText("Hold to go back", 280, 2, ST77XX_WHITE);
}

// ---- Setup mode screen ----
static void centreFit(const char *text, int y, uint16_t colour) {
  int size = (strlen(text) * 18 <= SCREEN_W) ? 3 : 2;   // Smaller if it won't fit
  centreText(text, y, size, colour);
}

void drawSetup(int presetNumber) {
  char editing[24];
  snprintf(editing, sizeof(editing), "Editing preset %d", presetNumber);

  tft.fillScreen(ST77XX_BLACK);
  centreText("Setup mode", 12, 3, ST77XX_CYAN);
  centreText(editing, 44, 2, ST77XX_WHITE);

  centreText("1. Join this Wi-Fi:", 82, 2, ST77XX_WHITE);
  centreFit(SETUP_WIFI_NAME, 105, ST77XX_YELLOW);
  centreText("Password:", 140, 2, ST77XX_WHITE);
  centreFit(SETUP_WIFI_PASSWORD, 163, ST77XX_YELLOW);

  centreText("2. Open in browser:", 205, 2, ST77XX_WHITE);
  centreFit(SETUP_ADDRESS, 228, ST77XX_YELLOW);

  centreText("Press when finished", 285, 2, ST77XX_GREEN);
}
