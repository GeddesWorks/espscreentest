#include "display_driver.h"

#include "board_config.h"

BoardDisplay::BoardDisplay() {
  {
    auto cfg = bus_.config();
    cfg.spi_host = VSPI_HOST;
    cfg.spi_mode = 0;
    cfg.freq_write = 40000000;
    cfg.freq_read = 16000000;
    cfg.spi_3wire = false;
    cfg.use_lock = true;
    cfg.dma_channel = SPI_DMA_CH_AUTO;
    cfg.pin_sclk = board::kTftSclk;
    cfg.pin_mosi = board::kTftMosi;
    cfg.pin_miso = board::kTftMiso;
    cfg.pin_dc = board::kTftDc;
    bus_.config(cfg);
    panel_.setBus(&bus_);
  }

  {
    auto cfg = panel_.config();
    cfg.pin_cs = board::kTftCs;
    cfg.pin_rst = board::kTftRst;
    cfg.pin_busy = -1;
    cfg.panel_width = board::kScreenWidth;
    cfg.panel_height = board::kScreenHeight;
    cfg.offset_x = 0;
    cfg.offset_y = 0;
    cfg.offset_rotation = 0;
    cfg.dummy_read_pixel = 8;
    cfg.dummy_read_bits = 1;
    cfg.readable = true;
    cfg.invert = false;
    cfg.rgb_order = false;
    cfg.dlen_16bit = false;
    cfg.bus_shared = false;
    panel_.config(cfg);
  }

  {
    auto cfg = backlight_.config();
    cfg.pin_bl = board::kTftBacklight;
    cfg.invert = !board::kBacklightOnHigh;
    cfg.freq = 44100;
    cfg.pwm_channel = 7;
    backlight_.config(cfg);
    panel_.setLight(&backlight_);
  }

  setPanel(&panel_);
}
