#include "SundialGeometry.h"
#include <math.h>

namespace {
constexpr double DEG_TO_RAD_D = 3.14159265358979323846 / 180.0;
}

std::vector<HourLine> SundialGeometry::computeHourLines(double latitudeDeg) {
    std::vector<HourLine> lines;
    double phiRad = latitudeDeg * DEG_TO_RAD_D;
    double sinPhi = sin(phiRad);

    // Lignes horaires de 5h à 19h (heures solaires diurnes usuelles)
    for (int h = 5; h <= 19; ++h) {
        double hourAngleDeg = 15.0 * (static_cast<double>(h) - 12.0);
        double hourAngleRad = hourAngleDeg * DEG_TO_RAD_D;

        // tan(theta) = sin(phi) * tan(H)
        // Utilisation de atan2 pour préserver le quadrant
        double thetaRad = atan2(sinPhi * sin(hourAngleRad), cos(hourAngleRad));

        // Dans l'hémisphère Nord (phi >= 0), la ligne de midi (12h) pointe vers le Nord (angle 0).
        // Dans l'hémisphère Sud (phi < 0), la ligne de midi pointe vers le Sud (angle PI).
        float screenAngle = static_cast<float>(thetaRad);
        if (latitudeDeg < 0.0) {
            screenAngle += static_cast<float>(M_PI);
        }

        HourLine line;
        line.hour = h;
        line.angleRad = screenAngle;
        line.visible = true;
        lines.push_back(line);
    }

    return lines;
}

ShadowVector SundialGeometry::computeShadow(double azimuthDeg, double elevationDeg, float gnomonHeight, float maxShadowLength) {
    ShadowVector shadow;

    // Soleil sous l'horizon : pas d'ombre
    if (elevationDeg <= 0.5) {
        shadow.visible = false;
        return shadow;
    }

    double elRad = elevationDeg * DEG_TO_RAD_D;
    double tanEl = tan(elRad);
    if (tanEl < 1e-4) {
        tanEl = 1e-4;
    }

    float rawLength = static_cast<float>(gnomonHeight / tanEl);
    if (rawLength > maxShadowLength) {
        rawLength = maxShadowLength;
    }
    if (rawLength < 0.0f) {
        rawLength = 0.0f;
    }

    // L'ombre pointe à l'opposé de l'azimut solaire
    double shadowAzimuthDeg = fmod(azimuthDeg + 180.0, 360.0);
    double shadowAzimuthRad = shadowAzimuthDeg * DEG_TO_RAD_D;

    // Convention écran : Nord = haut (-Y), Est = droite (+X)
    float dx = static_cast<float>(sin(shadowAzimuthRad));
    float dy = static_cast<float>(-cos(shadowAzimuthRad));

    shadow.visible = true;
    shadow.lengthPx = rawLength;
    shadow.dirX = dx;
    shadow.dirY = dy;
    shadow.endX = dx * rawLength;
    shadow.endY = dy * rawLength;

    return shadow;
}
