#include "SundialRenderer.h"
#include <WiFi.h>
#include <math.h>
#include <stdio.h>

namespace {
constexpr int CX = 120;
constexpr int CY = 120;
constexpr int OUTER_RADIUS = 114;
constexpr int DIAL_RADIUS = 96;
constexpr int LABEL_RADIUS = 104;

// Palette jour
constexpr uint16_t COL_BG_DAY = 0x1082;
constexpr uint16_t COL_DIAL_DAY = 0x2124;
constexpr uint16_t COL_RING_DAY = 0xCE59;

// Palette nuit
constexpr uint16_t COL_BG_NIGHT = 0x0000;
constexpr uint16_t COL_DIAL_NIGHT = 0x0842;
constexpr uint16_t COL_RING_NIGHT = 0x4228;

constexpr uint16_t COL_HOUR_LINE = 0x6B4D;
constexpr uint16_t COL_NOON_LINE = 0xFD20;
constexpr uint16_t COL_SHADOW = 0x0000;
constexpr uint16_t COL_GNOMON = 0xF800;
constexpr uint16_t COL_TEXT = 0xFFFF;
constexpr uint16_t COL_SUBTEXT = 0xBDF7;
constexpr uint16_t COL_SOLAR = 0xFFE0;

void formatUtcHoursToLocal(double utcHours, char* out, size_t len) {
    // Approximation simple via décalage local actuel
    time_t now = time(nullptr);
    struct tm localTm{}, utcTm{};
    localtime_r(&now, &localTm);
    gmtime_r(&now, &utcTm);
    int diffMin = (localTm.tm_hour - utcTm.tm_hour) * 60 + (localTm.tm_min - utcTm.tm_min);
    if (diffMin < -720) diffMin += 1440;
    if (diffMin > 720) diffMin -= 1440;

    double localH = fmod(utcHours + diffMin / 60.0 + 24.0, 24.0);
    int h = static_cast<int>(localH);
    int m = static_cast<int>(round((localH - h) * 60.0)) % 60;
    snprintf(out, len, "%02d:%02d", h, m);
}
}

void SundialRenderer::render(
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
) {
    bool isNight = solar.valid && (solar.elevationDeg <= 0.5);
    uint16_t colBg = isNight ? COL_BG_NIGHT : COL_BG_DAY;
    uint16_t colDial = isNight ? COL_DIAL_NIGHT : COL_DIAL_DAY;
    uint16_t colRing = isNight ? COL_RING_NIGHT : COL_RING_DAY;

    canvas.fillScreen(colBg);

    if (mode == DisplayViewMode::DETAILS) {
        canvas.drawCircle(CX, CY, OUTER_RADIUS, colRing);
        canvas.setTextDatum(middle_center);
        canvas.setTextSize(1);
        canvas.setTextColor(colRing);
        canvas.drawString(locationName, CX, 28);

        char buf[40];
        snprintf(buf, sizeof(buf), "%.2f, %.2f", latitudeDeg, longitudeDeg);
        canvas.setTextColor(COL_SUBTEXT);
        canvas.drawString(buf, CX, 44);

        if (localTime.valid) {
            snprintf(buf, sizeof(buf), "Legale  %02d:%02d:%02d", localTime.hour, localTime.minute, localTime.second);
            canvas.setTextColor(COL_TEXT);
            canvas.drawString(buf, CX, 68);
        }

        if (solar.valid) {
            snprintf(buf, sizeof(buf), "Solaire %02d:%02d:%02d", solar.solarHour, solar.solarMinute, solar.solarSecond);
            canvas.setTextColor(COL_SOLAR);
            canvas.drawString(buf, CX, 86);

            snprintf(buf, sizeof(buf), "Az %.1f  El %.1f", solar.azimuthDeg, solar.elevationDeg);
            canvas.setTextColor(COL_TEXT);
            canvas.drawString(buf, CX, 108);

            snprintf(buf, sizeof(buf), "Eq. Temps: %+.1f min", solar.equationOfTimeMin);
            canvas.setTextColor(COL_SUBTEXT);
            canvas.drawString(buf, CX, 126);

            if (solar.hasSunriseSunset) {
                char sr[8], ss[8];
                formatUtcHoursToLocal(solar.sunriseUtcHours, sr, sizeof(sr));
                formatUtcHoursToLocal(solar.sunsetUtcHours, ss, sizeof(ss));
                snprintf(buf, sizeof(buf), "Lever %s  Coucher %s", sr, ss);
                canvas.setTextColor(COL_NOON_LINE);
                canvas.drawString(buf, CX, 148);
            }
        }

        if (wifiConnected) {
            snprintf(buf, sizeof(buf), "IP: %s", WiFi.localIP().toString().c_str());
            canvas.setTextColor(TFT_GREEN);
        } else {
            snprintf(buf, sizeof(buf), "AP: 192.168.4.1");
            canvas.setTextColor(TFT_ORANGE);
        }
        canvas.drawString(buf, CX, 178);

        canvas.setTextColor(COL_SUBTEXT);
        canvas.drawString("Tap: retour cadran", CX, 206);
        return;
    }

    // --- VUE CADRAN PRINCIPAL ---
    canvas.fillCircle(CX, CY, OUTER_RADIUS, colDial);
    canvas.drawCircle(CX, CY, OUTER_RADIUS, colRing);
    canvas.drawCircle(CX, CY, DIAL_RADIUS, 0x4208);

    // Arc diurne du Soleil sur le pourtour (si lever/coucher disponibles)
    if (solar.valid && solar.hasSunriseSunset) {
        float srAngle = static_cast<float>((solar.sunriseUtcHours / 24.0) * 360.0 - 90.0);
        float ssAngle = static_cast<float>((solar.sunsetUtcHours / 24.0) * 360.0 - 90.0);
        canvas.drawArc(CX, CY, OUTER_RADIUS - 2, OUTER_RADIUS - 4, srAngle, ssAngle, 0x4208);

        if (!isNight) {
            double utcH = TimeManager::getUtcHoursDecimal(TimeManager::getUtcTimestamp());
            float sunRad = static_cast<float>((utcH / 24.0) * 2.0 * M_PI - M_PI_2);
            int sx = CX + static_cast<int>(cosf(sunRad) * (OUTER_RADIUS - 3));
            int sy = CY + static_cast<int>(sinf(sunRad) * (OUTER_RADIUS - 3));
            canvas.fillCircle(sx, sy, 3, COL_SOLAR);
        }
    }

    // Lignes horaires et chiffres
    canvas.setTextDatum(middle_center);
    canvas.setTextSize(1);
    for (const auto& line : hourLines) {
        if (!line.visible) continue;

        float dx = sinf(line.angleRad);
        float dy = -cosf(line.angleRad);

        int x1 = CX + static_cast<int>(dx * 10.0f);
        int y1 = CY + static_cast<int>(dy * 10.0f);
        int x2 = CX + static_cast<int>(dx * DIAL_RADIUS);
        int y2 = CY + static_cast<int>(dy * DIAL_RADIUS);

        uint16_t lineCol = (line.hour == 12) ? COL_NOON_LINE : COL_HOUR_LINE;
        canvas.drawLine(x1, y1, x2, y2, lineCol);

        if (line.hour % 2 == 0 || line.hour == 12) {
            int lx = CX + static_cast<int>(dx * LABEL_RADIUS);
            int ly = CY + static_cast<int>(dy * LABEL_RADIUS);
            canvas.setTextColor(line.hour == 12 ? COL_NOON_LINE : COL_SUBTEXT);
            canvas.drawNumber(line.hour, lx, ly);
        }
    }

    // Repère Nord discret
    canvas.setTextColor(COL_NOON_LINE);
    canvas.drawString("N", CX, 26);

    // Ombre virtuelle conique
    if (shadow.visible) {
        int sx = CX + static_cast<int>(roundf(shadow.endX));
        int sy = CY + static_cast<int>(roundf(shadow.endY));
        int px = static_cast<int>(roundf(-shadow.dirY * 2.5f));
        int py = static_cast<int>(roundf(shadow.dirX * 2.5f));
        canvas.fillTriangle(CX + px, CY + py, CX - px, CY - py, sx, sy, COL_SHADOW);
        canvas.fillCircle(sx, sy, 1, COL_SHADOW);
    }

    // Gnomon central
    canvas.fillCircle(CX, CY, 4, colRing);
    canvas.fillCircle(CX, CY, 2, COL_GNOMON);

    // Zone supérieure : Heure légale & Date
    char buf[32];
    if (localTime.valid) {
        snprintf(buf, sizeof(buf), "%02d:%02d:%02d", localTime.hour, localTime.minute, localTime.second);
        canvas.setTextColor(COL_TEXT);
        canvas.setTextSize(2);
        canvas.drawString(buf, CX, 158);

        snprintf(buf, sizeof(buf), "%02d/%02d/%04d", localTime.day, localTime.month, localTime.year);
        canvas.setTextColor(COL_SUBTEXT);
        canvas.setTextSize(1);
        canvas.drawString(buf, CX, 176);
    } else {
        canvas.setTextColor(TFT_ORANGE);
        canvas.setTextSize(1);
        canvas.drawString("ATTENTE NTP...", CX, 158);
    }

    // Zone inférieure : Heure solaire vraie & Infos
    if (solar.valid) {
        snprintf(buf, sizeof(buf), "SOL %02d:%02d", solar.solarHour, solar.solarMinute);
        canvas.setTextColor(COL_SOLAR);
        canvas.setTextSize(2);
        canvas.drawString(buf, CX, 194);

        if (isNight) {
            canvas.setTextColor(COL_SUBTEXT);
            canvas.setTextSize(1);
            canvas.drawString("Nuit", CX, 212);
        } else {
            snprintf(buf, sizeof(buf), "Az %.0f  El %.0f", solar.azimuthDeg, solar.elevationDeg);
            canvas.setTextColor(COL_SUBTEXT);
            canvas.setTextSize(1);
            canvas.drawString(buf, CX, 212);
        }
    }

    // Indicateur discret Wi-Fi / NTP en haut
    uint16_t statusCol = ntpSynced ? TFT_GREEN : (wifiConnected ? TFT_YELLOW : TFT_RED);
    canvas.fillCircle(CX, 14, 3, statusCol);
}
