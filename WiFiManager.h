#pragma once

#include <WiFiS3.h>
#include <Arduino.h>
#include "Config.h"

class WiFiManager final {
    private:
        WiFiServer server{80};

    public:
        void begin();
        void handleRequest(double ambientTemp, double objectTemp);
};