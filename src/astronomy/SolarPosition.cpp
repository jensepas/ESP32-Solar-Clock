#include "SolarPosition.h"
#include "../time/TimeManager.h"
#include <SolarCalculator.h>
#include <math.h>

double SolarPosition::computeTrueSolarTimeHours(double utcHoursDecimal, double longitudeDeg, double eqOfTimeMinutes) {
    double solarHours = utcHoursDecimal + (longitudeDeg / 15.0) + (eqOfTimeMinutes / 60.0);
    // Normalisation dans [0, 24)
    solarHours = fmod(solarHours, 24.0);
    if (solarHours < 0.0) {
        solarHours += 24.0;
    }
    return solarHours;
}

SolarData SolarPosition::compute(time_t utc, double latitudeDeg, double longitudeDeg) {
    SolarData data;
    if (utc <= 1704067200) {
        data.valid = false;
        return data;
    }

    double az = 0.0;
    double el = 0.0;
    double eqMin = 0.0;

    calcHorizontalCoordinates(utc, latitudeDeg, longitudeDeg, az, el);
    calcEquationOfTime(utc, eqMin);

    // Normalisation azimut [0, 360)
    az = fmod(az, 360.0);
    if (az < 0.0) {
        az += 360.0;
    }

    double utcHours = TimeManager::getUtcHoursDecimal(utc);
    double solarHours = computeTrueSolarTimeHours(utcHours, longitudeDeg, eqMin);

    int totalSeconds = static_cast<int>(round(solarHours * 3600.0)) % 86400;
    if (totalSeconds < 0) {
        totalSeconds += 86400;
    }

    data.valid = true;
    data.azimuthDeg = az;
    data.elevationDeg = el;
    data.equationOfTimeMin = eqMin;
    data.solarTimeHours = solarHours;
    data.solarHour = totalSeconds / 3600;
    data.solarMinute = (totalSeconds % 3600) / 60;
    data.solarSecond = totalSeconds % 60;

    double transit = 0.0, sunrise = 0.0, sunset = 0.0;
    calcSunriseSunset(utc, latitudeDeg, longitudeDeg, transit, sunrise, sunset);
    if (!isnan(sunrise) && !isnan(sunset)) {
        data.hasSunriseSunset = true;
        data.transitUtcHours = transit;
        data.sunriseUtcHours = sunrise;
        data.sunsetUtcHours = sunset;
    }

    return data;
}
