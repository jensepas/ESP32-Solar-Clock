#include "NtpManager.h"
#include <time.h>

NtpManager::NtpManager(const char* server1, const char* server2, const char* timezonePosix, uint32_t syncIntervalMs)
    : _server1(server1),
      _server2(server2),
      _timezonePosix(timezonePosix),
      _syncIntervalMs(syncIntervalMs) {}

void NtpManager::begin() {
    // Configure le fuseau horaire même avant la synchro NTP
    setenv("TZ", _timezonePosix, 1);
    tzset();
}

void NtpManager::update(bool wifiConnected) {
    if (!wifiConnected) {
        return;
    }

    uint32_t nowMs = millis();
    if (!_configured || (nowMs - _lastSyncAttemptMs >= _syncIntervalMs)) {
        configTzTime(_timezonePosix, _server1, _server2);
        _configured = true;
        _lastSyncAttemptMs = nowMs;
    }
}

bool NtpManager::isTimeSynced() const {
    time_t now = time(nullptr);
    // Considère l'heure valide si > 1er janvier 2024 (1704067200)
    return now > 1704067200;
}

uint32_t NtpManager::getLastSyncMillis() const {
    return _lastSyncAttemptMs;
}
