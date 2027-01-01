#pragma once

#include <LovyanGFX.hpp>
#include <vector>
#include "../astronomy/SolarPosition.h"
#include "../astronomy/SundialGeometry.h"
#include "../time/TimeManager.h"

enum class DisplayViewMode {
    DIAL,
    DETAILS
};

class SundialRenderer {
public:
    static void render(
        lgfx::LGFX_Sprite& canvas,
        DisplayViewMode mode,
        const std::vector<HourLine>& hourLines,
        const ShadowVector& shadow,
        const SolarData& solar,
        const LocalTimeInfo& localTime,
        const char* locationName,
        double latitudeDeg,
        double longitudeDeg,
        bool wifiConnected,
        bool ntpSynced
    );
};
