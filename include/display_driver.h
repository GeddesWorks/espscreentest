#pragma once

#include <LovyanGFX.hpp>

class BoardDisplay : public lgfx::LGFX_Device {
 public:
  BoardDisplay();

 private:
  lgfx::Panel_ILI9341 panel_;
  lgfx::Bus_SPI bus_;
  lgfx::Light_PWM backlight_;
};
