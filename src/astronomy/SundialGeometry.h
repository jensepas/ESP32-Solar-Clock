#pragma once

#include <Arduino.h>
#include <vector>

struct HourLine {
    int hour;           // Heure solaire (ex: 6..18)
    float angleRad;     // Angle sur le cadran (0 = Nord/-Y, sens horaire)
    bool visible;
};

struct ShadowVector {
    bool visible = false;
    float lengthPx = 0.0f;
    float dirX = 0.0f;  // Composante X normalisée à l'écran
    float dirY = 0.0f;  // Composante Y normalisée à l'écran
    float endX = 0.0f;  // Extrémité relative au centre
    float endY = 0.0f;
};

class SundialGeometry {
public:
    static std::vector<HourLine> computeHourLines(double latitudeDeg);
    static ShadowVector computeShadow(double azimuthDeg, double elevationDeg, float gnomonHeight, float maxShadowLength);
};
