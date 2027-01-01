#pragma once

#include <Arduino.h>

/**
 * Configuration globale de l'application.
 * Note : Les coordonnées par défaut sont une position de test (Paris).
 * Modifiez les identifiants Wi-Fi et la position selon vos besoins.
 */
struct AppConfig {
    // Position géographique (signée : Nord+, Sud-, Est+, Ouest-)
    double latitudeDeg;
    double longitudeDeg;
    const char* locationName;

    // Fuseau horaire POSIX/TZ pour ESP32 (ex: Europe/Paris)
    // "CET-1CEST,M3.5.0,M10.5.0/3" correspond à Europe/Paris
    const char* timezonePosix;

    // Paramètres du cadran solaire
    float gnomonHeight;         // Hauteur virtuelle du gnomon (en pixels ou unité cohérente)
    float maxShadowLength;      // Longueur maximale affichée de l'ombre (en pixels)
    uint32_t solarUpdateIntervalMs; // Intervalle de recalcul solaire (ms)

    // Paramètres réseau et NTP
    const char* wifiSsid;
    const char* wifiPassword;
    const char* ntpServer1;
    const char* ntpServer2;
    uint32_t ntpSyncIntervalMs;
};

// Configuration par défaut (à adapter)
inline AppConfig getDefaultConfig() {
    return AppConfig{
        .latitudeDeg = 48.8566,          // Paris (position de test)
        .longitudeDeg = 2.3522,          // Paris (position de test)
        .locationName = "Paris",
        .timezonePosix = "CET-1CEST,M3.5.0,M10.5.0/3", // Europe/Paris
        .gnomonHeight = 35.0f,
        .maxShadowLength = 95.0f,
        .solarUpdateIntervalMs = 15000,  // 15 secondes
        .wifiSsid = "",
        .wifiPassword = "",
        .ntpServer1 = "pool.ntp.org",
        .ntpServer2 = "time.nist.gov",
        .ntpSyncIntervalMs = 3600000     // 1 heure
    };
}
