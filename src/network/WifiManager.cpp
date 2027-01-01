#include "WifiManager.h"
#include <WiFi.h>

WifiManager::WifiManager(const char* ssid, const char* password)
    : _ssid(ssid), _password(password) {}

void WifiManager::begin() {
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    WiFi.begin(_ssid, _password);
    _lastReconnectAttemptMs = millis();
}

void WifiManager::update() {
    if (_ssid == nullptr || _ssid[0] == '\0' || isConnected()) {
        return;
    }
    uint32_t now = millis();
    if (now - _lastReconnectAttemptMs >= RECONNECT_INTERVAL_MS) {
        _lastReconnectAttemptMs = now;
        WiFi.disconnect(false, false);
        WiFi.begin(_ssid, _password);
    }
}

bool WifiManager::isConnected() const {
    return WiFi.status() == WL_CONNECTED;
}

int32_t WifiManager::getRssi() const {
    return isConnected() ? WiFi.RSSI() : 0;
}
