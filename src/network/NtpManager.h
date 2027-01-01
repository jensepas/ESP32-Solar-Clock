#pragma once

#include <Arduino.h>

class NtpManager {
public:
    NtpManager(const char* server1, const char* server2, const char* timezonePosix, uint32_t syncIntervalMs);

    void begin();
    void update(bool wifiConnected);

    bool isTimeSynced() const;
    uint32_t getLastSyncMillis() const;

private:
    const char* _server1;
    const char* _server2;
    const char* _timezonePosix;
    uint32_t _syncIntervalMs;
    uint32_t _lastSyncAttemptMs = 0;
    bool _configured = false;
};
