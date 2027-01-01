#pragma once

#include <Arduino.h>

class WifiManager {
public:
    WifiManager(const char* ssid, const char* password);

    void begin();
    void update();

    bool isConnected() const;
    int32_t getRssi() const;

private:
    const char* _ssid;
    const char* _password;
    uint32_t _lastReconnectAttemptMs = 0;
    static constexpr uint32_t RECONNECT_INTERVAL_MS = 15000;
};
