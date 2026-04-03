#include <Arduino.h>
#include <LovyanGFX.hpp>

#include "board_config.h"
#include "display_driver.h"

namespace {

BoardDisplay display;

struct DemoState {
  uint32_t frame = 0;
  uint32_t lastFpsReportMs = 0;
  uint32_t framesThisSecond = 0;
  uint32_t fps = 0;
};

DemoState state;

uint16_t AccentColor(uint32_t millis_now) {
  const uint8_t phase = (millis_now / 8) % 255;
  return display.color888(255 - phase, 80 + (phase / 2), phase);
}

void DrawHeader(uint32_t millis_now) {
  display.fillRect(0, 0, board::kScreenWidth, 36, display.color565(18, 26, 43));
  display.setTextColor(TFT_WHITE, display.color565(18, 26, 43));
  display.setTextSize(2);
  display.setCursor(10, 10);
  display.print("IdeaSpark Screen Test");

  display.setTextSize(1);
  display.setCursor(228, 12);
  display.printf("%lus", millis_now / 1000);
}

void DrawFooter() {
  display.fillRect(0, 220, board::kScreenWidth, 20, display.color565(22, 30, 46));
  display.setTextColor(display.color565(180, 196, 220), display.color565(22, 30, 46));
  display.setTextSize(1);
  display.setCursor(8, 226);
  display.print("Ready for future widgets: Wi-Fi, sensors, touch, status pages");
}

void DrawDiagnostics(uint32_t millis_now) {
  const int bodyY = 48;
  const int bodyH = 162;
  const uint16_t panelColor = display.color565(239, 242, 247);
  const uint16_t accent = AccentColor(millis_now);

  display.fillRect(0, bodyY, board::kScreenWidth, bodyH, panelColor);

  display.drawRoundRect(10, 56, 145, 68, 10, accent);
  display.drawRoundRect(165, 56, 145, 68, 10, accent);
  display.drawRoundRect(10, 132, 300, 70, 10, accent);

  display.setTextColor(TFT_BLACK, panelColor);
  display.setTextSize(2);
  display.setCursor(24, 72);
  display.print("Frame");
  display.setCursor(180, 72);
  display.print("FPS");

  display.setTextColor(accent, panelColor);
  display.setTextSize(3);
  display.setCursor(24, 95);
  display.printf("%lu", state.frame);
  display.setCursor(180, 95);
  display.printf("%lu", state.fps);

  display.setTextColor(TFT_BLACK, panelColor);
  display.setTextSize(2);
  display.setCursor(22, 146);
  display.print("Animation / panel sanity check");

  const int barX = 24;
  const int barY = 176;
  const int barW = 272;
  const int barH = 12;
  const int fillW = (millis_now / 12) % (barW + 40);

  display.drawRect(barX, barY, barW, barH, display.color565(110, 120, 140));
  display.fillRect(barX + 1, barY + 1, barW - 2, barH - 2, display.color565(226, 232, 240));
  if (fillW > 0) {
    display.fillRect(barX + 1, barY + 1, min(fillW, barW - 2), barH - 2, accent);
  }
}

void UpdateFps(uint32_t millis_now) {
  state.framesThisSecond++;
  if (millis_now - state.lastFpsReportMs >= 1000) {
    state.fps = state.framesThisSecond;
    state.framesThisSecond = 0;
    state.lastFpsReportMs = millis_now;
  }
}

void DrawBootSplash() {
  display.fillScreen(display.color565(9, 14, 24));
  display.setTextColor(TFT_WHITE, display.color565(9, 14, 24));
  display.setTextDatum(textdatum_t::middle_center);
  display.setTextSize(2);
  display.drawString("ESP32 display starter", board::kScreenWidth / 2, 90);
  display.setTextSize(1);
  display.drawString("Bringing up panel and backlight...", board::kScreenWidth / 2, 122);
  delay(900);
  display.setTextDatum(textdatum_t::top_left);
}

}  // namespace

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println();
  Serial.println("Booting display test...");

  display.init();
  display.setRotation(board::kScreenRotation);
  display.setBrightness(192);
  DrawBootSplash();
}

void loop() {
  const uint32_t millis_now = millis();

  UpdateFps(millis_now);
  DrawHeader(millis_now);
  DrawDiagnostics(millis_now);
  DrawFooter();

  state.frame++;
  delay(16);
}
