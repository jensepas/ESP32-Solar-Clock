#include "TouchManager.h"
#include <Wire.h>

TouchManager::TouchManager(int sdaPin, int sclPin, uint8_t i2cAddr)
    : _sdaPin(sdaPin), _sclPin(sclPin), _i2cAddr(i2cAddr) {}

void TouchManager::begin() {
    Wire.begin(_sdaPin, _sclPin);
    Wire.setClock(400000);
}

bool TouchManager::pollTap() {
    Wire.beginTransmission(_i2cAddr);
    Wire.write(0x02); // Registre FingerNum du CST816
    if (Wire.endTransmission(false) != 0) {
        return false;
    }

    if (Wire.requestFrom(_i2cAddr, static_cast<uint8_t>(1)) != 1) {
        return false;
    }

    uint8_t fingers = Wire.read();
    bool touched = (fingers > 0 && fingers < 10);
    uint32_t now = millis();

    bool tapped = false;
    if (touched && !_wasTouched && (now - _lastTapMs >= TAP_DEBOUNCE_MS)) {
        tapped = true;
        _lastTapMs = now;
    }
    _wasTouched = touched;
    return tapped;
}
