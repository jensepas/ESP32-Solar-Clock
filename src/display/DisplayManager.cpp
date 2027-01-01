#include "DisplayManager.h"

LGFX::LGFX() {
    {
        auto cfg = _bus_instance.config();
        cfg.spi_host = SPI2_HOST;
        cfg.spi_mode = 0;
        cfg.freq_write = 40000000;
        cfg.freq_read = 16000000;
        cfg.spi_3wire = true;
        cfg.use_lock = true;
        cfg.dma_channel = SPI_DMA_CH_AUTO;
        cfg.pin_sclk = 6;
        cfg.pin_mosi = 7;
        cfg.pin_miso = -1;
        cfg.pin_dc = 2;
        _bus_instance.config(cfg);
        _panel_instance.setBus(&_bus_instance);
    }
    {
        auto cfg = _panel_instance.config();
        cfg.pin_cs = 10;
        cfg.pin_rst = 1;
        cfg.pin_busy = -1;
        cfg.panel_width = 240;
        cfg.panel_height = 240;
        cfg.offset_x = 0;
        cfg.offset_y = 0;
        cfg.offset_rotation = 0;
        cfg.dummy_read_pixel = 8;
        cfg.dummy_read_bits = 1;
        cfg.readable = false;
        cfg.invert = true;
        cfg.rgb_order = true;
        cfg.dlen_16bit = false;
        cfg.bus_shared = false;
        _panel_instance.config(cfg);
    }
    {
        auto cfg = _light_instance.config();
        // GPIO 3 pour le rétroéclairage sur cette carte ESP32-C3
        cfg.pin_bl = 3;
        cfg.invert = false;
        cfg.freq = 44100;
        // ESP32-C3 n'a que 6 canaux LEDC (0..5)
        cfg.pwm_channel = 0;
        _light_instance.config(cfg);
        _panel_instance.setLight(&_light_instance);
    }
    setPanel(&_panel_instance);
}

DisplayManager::DisplayManager() : _sprite(&_tft) {}

bool DisplayManager::begin() {
    pinMode(3, OUTPUT);
    digitalWrite(3, HIGH);

    _tft.init();
    _tft.setRotation(0);
    _tft.setBrightness(200);
    _tft.fillScreen(TFT_RED);
    delay(200);

    // 8 bits = 57.6 Ko (contre 115.2 Ko en 16 bits), indispensable sans PSRAM sur ESP32-C3
    _sprite.setColorDepth(8);
    _spriteReady = _sprite.createSprite(240, 240);
    if (!_spriteReady) {
        _tft.fillScreen(TFT_BLUE);
        _tft.setTextColor(TFT_WHITE);
        _tft.setTextDatum(middle_center);
        _tft.drawString("SPRITE FAIL", 120, 120);
    }
    return _spriteReady;
}

lgfx::LGFX_Sprite& DisplayManager::getCanvas() {
    return _sprite;
}

void DisplayManager::pushCanvas() {
    if (_spriteReady) {
        _sprite.pushSprite(0, 0);
    }
}

void DisplayManager::setBrightness(uint8_t brightness) {
    _tft.setBrightness(brightness);
}
