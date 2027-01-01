#pragma once

#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device {
    lgfx::Panel_GC9A01 _panel_instance;
    lgfx::Bus_SPI _bus_instance;
    lgfx::Light_PWM _light_instance;

public:
    LGFX();
};

class DisplayManager {
public:
    DisplayManager();

    bool begin();
    lgfx::LGFX_Sprite& getCanvas();
    void pushCanvas();
    void setBrightness(uint8_t brightness);

private:
    LGFX _tft;
    lgfx::LGFX_Sprite _sprite;
    bool _spriteReady = false;
};
