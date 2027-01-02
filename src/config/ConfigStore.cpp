#include "ConfigStore.h"
#include <Preferences.h>

RuntimeConfig ConfigStore::load() {
    AppConfig def = getDefaultConfig();
    RuntimeConfig cfg;

    Preferences prefs;
    prefs.begin("SolarClock", true);
    cfg.latitudeDeg = prefs.getDouble("lat", def.latitudeDeg);
    cfg.longitudeDeg = prefs.getDouble("lon", def.longitudeDeg);
    cfg.locationName = prefs.getString("loc", def.locationName);
    cfg.wifiSsid = prefs.getString("ssid", def.wifiSsid);
    cfg.wifiPassword = prefs.getString("pass", def.wifiPassword);
    cfg.timezonePosix = prefs.getString("tz", def.timezonePosix);
    prefs.end();

    cfg.gnomonHeight = def.gnomonHeight;
    cfg.maxShadowLength = def.maxShadowLength;
    cfg.solarUpdateIntervalMs = def.solarUpdateIntervalMs;
    cfg.ntpServer1 = def.ntpServer1;
    cfg.ntpServer2 = def.ntpServer2;
    cfg.ntpSyncIntervalMs = def.ntpSyncIntervalMs;
    return cfg;
}

void ConfigStore::save(const RuntimeConfig& cfg) {
    Preferences prefs;
    prefs.begin("SolarClock", false);
    prefs.putDouble("lat", cfg.latitudeDeg);
    prefs.putDouble("lon", cfg.longitudeDeg);
    prefs.putString("loc", cfg.locationName);
    prefs.putString("ssid", cfg.wifiSsid);
    prefs.putString("pass", cfg.wifiPassword);
    prefs.putString("tz", cfg.timezonePosix);
    prefs.end();
}
