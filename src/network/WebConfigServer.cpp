#include "WebConfigServer.h"
#include <WiFi.h>

WebConfigServer::WebConfigServer(RuntimeConfig& config)
    : _config(config), _server(80) {}

void WebConfigServer::begin(bool captivePortal) {
    _captive = captivePortal;
    if (_captive) {
        _dnsServer.start(53, "*", WiFi.softAPIP());
    }
    _server.on("/", HTTP_GET, [this]() { handleRoot(); });
    _server.on("/save", HTTP_POST, [this]() { handleSave(); });
    _server.onNotFound([this]() { handleRoot(); });
    _server.begin();
}

void WebConfigServer::handleClient() {
    if (_captive) {
        _dnsServer.processNextRequest();
    }
    _server.handleClient();
}

void WebConfigServer::handleRoot() {
    String html = "<!DOCTYPE html><html><head><meta charset='utf-8'>"
                  "<meta name='viewport' content='width=device-width,initial-scale=1'>"
                  "<title>Cadran Solaire</title>"
                  "<style>body{font-family:sans-serif;max-width:420px;margin:24px auto;padding:0 16px;background:#111;color:#eee}"
                  "input{width:100%;padding:8px;margin:6px 0 14px;box-sizing:border-box;background:#222;color:#fff;border:1px solid #444}"
                  "button{width:100%;padding:10px;background:#d4a017;color:#000;font-weight:bold;border:none;cursor:pointer}</style></head><body>"
                  "<h2>Configuration Cadran Solaire</h2>"
                  "<form method='POST' action='/save'>"
                  "<label>SSID Wi-Fi</label><input name='ssid' value='" + _config.wifiSsid + "'>"
                  "<label>Mot de passe Wi-Fi</label><input type='password' name='pass' value='" + _config.wifiPassword + "'>"
                  "<label>Lieu</label><input name='loc' value='" + _config.locationName + "'>"
                  "<label>Latitude (°)</label><input name='lat' value='" + String(_config.latitudeDeg, 6) + "'>"
                  "<label>Longitude (°)</label><input name='lon' value='" + String(_config.longitudeDeg, 6) + "'>"
                  "<label>Fuseau horaire (POSIX)</label><input name='tz' value='" + _config.timezonePosix + "'>"
                  "<button type='submit'>Enregistrer & Redémarrer</button></form></body></html>";
    _server.send(200, "text/html", html);
}

void WebConfigServer::handleSave() {
    if (_server.hasArg("ssid")) _config.wifiSsid = _server.arg("ssid");
    if (_server.hasArg("pass")) _config.wifiPassword = _server.arg("pass");
    if (_server.hasArg("loc")) _config.locationName = _server.arg("loc");
    if (_server.hasArg("lat")) _config.latitudeDeg = _server.arg("lat").toDouble();
    if (_server.hasArg("lon")) _config.longitudeDeg = _server.arg("lon").toDouble();
    if (_server.hasArg("tz")) _config.timezonePosix = _server.arg("tz");

    ConfigStore::save(_config);
    _server.send(200, "text/html", "<html><body style='background:#111;color:#eee;font-family:sans-serif;text-align:center;padding-top:40px'><h3>Enregistré ! Redémarrage...</h3></body></html>");
    delay(600);
    ESP.restart();
}
