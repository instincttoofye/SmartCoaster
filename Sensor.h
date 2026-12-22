#pragma once
#include <Adafruit_MLX90632.h>

class Sensor final {
    private:
        Adafruit_MLX90632 sensor;

        double ambientTemp = 0.0;
        double objectTemp = 0.0;

    public:
        bool begin();
        void scan();

        double getObjectTemp() const;
        double getAmbientTemp() const;
};