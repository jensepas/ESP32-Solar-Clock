#pragma once

#include <Arduino.h>

class TouchManager {
public:
    TouchManager(int sdaPin = 4, int sclPin = 5, uint8_t i2cAddr = 0x15);

    void begin();
    bool pollTap();

private:
    int _sdaPin;
    int _sclPin;
    uint8_t _i2cAddr;
    bool _wasTouched = false;
    uint32_t _lastTapMs = 0;
    static constexpr uint32_t TAP_DEBOUNCE_MS = 350;
};
