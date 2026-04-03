#pragma once

namespace board {

// These defaults target the popular ESP32-2432S028 / "Cheap Yellow Display"
// style pinout often sold under generic ESP-WROOM-32 listings.
// If your screen stays blank or colors look wrong, update these values first.
constexpr int kScreenWidth = 320;
constexpr int kScreenHeight = 240;
constexpr int kScreenRotation = 1;

constexpr int kTftMosi = 13;
constexpr int kTftMiso = 12;
constexpr int kTftSclk = 14;
constexpr int kTftCs = 15;
constexpr int kTftDc = 2;
constexpr int kTftRst = -1;
constexpr int kTftBacklight = 21;

constexpr bool kBacklightOnHigh = true;

}  // namespace board
