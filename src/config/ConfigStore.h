#pragma once

#include <Arduino.h>
#include "AppConfig.h"

struct RuntimeConfig {
    double latitudeDeg;
    double longitudeDeg;
    String locationName;
    String wifiSsid;
    String wifiPassword;
    String timezonePosix;
    float gnomonHeight;
    float maxShadowLength;
    uint32_t solarUpdateIntervalMs;
    String ntpServer1;
    String ntpServer2;
    uint32_t ntpSyncIntervalMs;
};

class ConfigStore {
public:
    static RuntimeConfig load();
    static void save(const RuntimeConfig& cfg);
};
