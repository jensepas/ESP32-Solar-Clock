#pragma once

#include <Arduino.h>
#include <WebServer.h>
#include <DNSServer.h>
#include "../config/ConfigStore.h"

class WebConfigServer {
public:
    explicit WebConfigServer(RuntimeConfig& config);

    void begin(bool captivePortal = false);
    void handleClient();

private:
    RuntimeConfig& _config;
    WebServer _server;
    DNSServer _dnsServer;
    bool _captive = false;

    void handleRoot();
    void handleSave();
};
