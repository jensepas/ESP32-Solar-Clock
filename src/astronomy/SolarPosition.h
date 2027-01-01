#pragma once

#include <Arduino.h>
#include <time.h>

struct SolarData {
    bool valid = false;
    double azimuthDeg = 0.0;        // 0° = Nord, 90° = Est, 180° = Sud, 270° = Ouest
    double elevationDeg = 0.0;      // Hauteur au-dessus de l'horizon (°)
    double equationOfTimeMin = 0.0; // Équation du temps (minutes)
    double solarTimeHours = 0.0;    // Heure solaire vraie [0, 24)
    int solarHour = 0;
    int solarMinute = 0;
    int solarSecond = 0;

    // Lever, transit et coucher du Soleil (en heures UTC décimales)
    bool hasSunriseSunset = false;
    double sunriseUtcHours = 0.0;
    double sunsetUtcHours = 0.0;
    double transitUtcHours = 0.0;
};

class SolarPosition {
public:
    static SolarData compute(time_t utc, double latitudeDeg, double longitudeDeg);
    static double computeTrueSolarTimeHours(double utcHoursDecimal, double longitudeDeg, double eqOfTimeMinutes);
};
