#include <Arduino.h>
#include <WiFi.h>
#include "config/ConfigStore.h"
#include "network/WifiManager.h"
#include "network/NtpManager.h"
#include "network/WebConfigServer.h"
#include "time/TimeManager.h"
#include "astronomy/SolarPosition.h"
#include "astronomy/SundialGeometry.h"
#include "display/DisplayManager.h"
#include "display/SundialRenderer.h"
#include "input/TouchManager.h"

static RuntimeConfig config;
static WifiManager* wifiMgr = nullptr;
static NtpManager* ntpMgr = nullptr;
static WebConfigServer* webServer = nullptr;
static DisplayManager displayMgr;
static TouchManager touchMgr;

static std::vector<HourLine> hourLines;
static SolarData currentSolar;
static ShadowVector currentShadow;
static DisplayViewMode viewMode = DisplayViewMode::DIAL;

static uint32_t lastSolarUpdateMs = 0;
static uint32_t lastRenderMs = 0;
static bool apStarted = false;
static constexpr uint32_t RENDER_INTERVAL_MS = 250;

void setup() {
    Serial.begin(115200);
    delay(300);

    config = ConfigStore::load();

    displayMgr.begin();
    touchMgr.begin();

    bool hasSsid = config.wifiSsid.length() > 0 && config.wifiSsid != "VOTRE_SSID_WIFI";

    wifiMgr = new WifiManager(config.wifiSsid.c_str(), config.wifiPassword.c_str());
    ntpMgr = new NtpManager(config.ntpServer1.c_str(), config.ntpServer2.c_str(), config.timezonePosix.c_str(), config.ntpSyncIntervalMs);
    webServer = new WebConfigServer(config);

    if (!hasSsid) {
        WiFi.mode(WIFI_AP);
        WiFi.softAP("SolarClock-Setup");
        apStarted = true;
        webServer->begin(true);
    } else {
        wifiMgr->begin();
        ntpMgr->begin();
        webServer->begin(false);
    }

    hourLines = SundialGeometry::computeHourLines(config.latitudeDeg);
}

void loop() {
    uint32_t nowMs = millis();

    wifiMgr->update();
    ntpMgr->update(wifiMgr->isConnected());
    webServer->handleClient();

    // Démarre un point d'accès de secours si pas de Wi-Fi après 10s
    if (!apStarted && !wifiMgr->isConnected() && nowMs > 10000) {
        WiFi.mode(WIFI_AP_STA);
        WiFi.softAP("SolarClock-Setup");
        apStarted = true;
    }

    if (touchMgr.pollTap()) {
        viewMode = (viewMode == DisplayViewMode::DIAL)
            ? DisplayViewMode::DETAILS
            : DisplayViewMode::DIAL;
        lastRenderMs = 0; // Rafraîchissement immédiat
    }

    if (nowMs - lastSolarUpdateMs >= config.solarUpdateIntervalMs || !currentSolar.valid) {
        lastSolarUpdateMs = nowMs;
        time_t utc = TimeManager::getUtcTimestamp();
        currentSolar = SolarPosition::compute(utc, config.latitudeDeg, config.longitudeDeg);
        if (currentSolar.valid) {
            currentShadow = SundialGeometry::computeShadow(
                currentSolar.azimuthDeg,
                currentSolar.elevationDeg,
                config.gnomonHeight,
                config.maxShadowLength
            );
            // Mode nuit automatique
            displayMgr.setBrightness(currentSolar.elevationDeg <= 0.5 ? 45 : 200);
        }
    }

    if (nowMs - lastRenderMs >= RENDER_INTERVAL_MS) {
        lastRenderMs = nowMs;
        LocalTimeInfo localTime = TimeManager::getLocalTimeInfo();
        SundialRenderer::render(
            displayMgr.getCanvas(),
            viewMode,
            hourLines,
            currentShadow,
            currentSolar,
            localTime,
            config.locationName.c_str(),
            config.latitudeDeg,
            config.longitudeDeg,
            wifiMgr->isConnected(),
            ntpMgr->isTimeSynced()
        );
        displayMgr.pushCanvas();
    }
}
