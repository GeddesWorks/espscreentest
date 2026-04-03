# ESP32 Screen Starter

This is a small starter project for an `ESP-WROOM-32` board with an SPI TFT display.
It begins as a screen smoke test, but the layout and files are set up so you can grow it
into a real gadget without scrapping the first pass.

## What it does

- Brings up the display and backlight.
- Shows an animated diagnostics screen so you can confirm:
  - the panel is alive
  - rotation looks right
  - colors look sane
  - redraws are happening smoothly
- Keeps board-specific pin definitions in one place.

## Assumption I made

The default pinout targets the common `ESP32-2432S028` / "Cheap Yellow Display" style boards
that are often sold as generic IdeaSpark or ESP-WROOM-32 display modules.

If your display stays blank, looks scrambled, or has the wrong colors, first edit:

- `include/board_config.h`

You will likely only need to change:

- screen size
- rotation
- SPI pins
- chip select / data-command / reset
- backlight pin and polarity

## Project layout

- `platformio.ini`: build target and library dependency
- `include/board_config.h`: all screen/pin settings in one place
- `include/display_driver.h`: display class declaration
- `src/display_driver.cpp`: LovyanGFX hardware config
- `src/main.cpp`: starter UI / test app

## Build and flash

This repo is set up for PlatformIO.

1. Install PlatformIO Core or use the VS Code PlatformIO extension.
2. Open this folder as a PlatformIO project.
3. Build and upload.

Example commands once PlatformIO is installed:

```bash
pio run
pio run -t upload
pio device monitor
```

If `pio` is not on your shell `PATH`, this repo also includes a local wrapper that keeps
PlatformIO state inside the project:

```bash
./scripts/pio-local.sh run
./scripts/pio-local.sh run -t upload
./scripts/pio-local.sh device monitor
```

## Good next ideas

- A Wi-Fi status panel with signal strength and local IP
- A tiny home dashboard for weather, calendar, or room sensors
- A touch-driven Pomodoro timer
- A bedside clock with ambient light dimming
- A serial debug console mirrored on the TFT
- A sensor lab UI for temperature, motion, or air quality modules

## Recommended next upgrade

Once the screen test is confirmed, the cleanest next step is usually to split the app into:

- `app/`
- `widgets/`
- `services/`

That makes it easy to add touch input, Wi-Fi, storage, and multiple screens without turning
`main.cpp` into a giant file.
