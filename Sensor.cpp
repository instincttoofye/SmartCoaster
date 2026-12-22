#include <Wire.h>
#include <Arduino.h>
#include "Sensor.h"
#include "Config.h"

bool Sensor::begin() {
    Wire1.begin();

    if (!sensor.begin(0x3A, &Wire1)) {
        return false;
    }

    sensor.setMode(MLX90632_MODE_CONTINUOUS);
    sensor.setRefreshRate(MLX90632_REFRESH_2HZ);
    sensor.resetNewData();

    return true;
}

void Sensor::scan() {
    if (sensor.isNewData())
  {
    double ambient = sensor.getAmbientTemperature();
    double object = sensor.getObjectTemperature();

    ambientTemp = ambient;

    double factor = (object - MIN_CALIBRATION_TEMP) /
                    (MAX_CALIBRATION_TEMP - MIN_CALIBRATION_TEMP);

    factor = constrain(factor, 0.0, 1.0);

    objectTemp = object + (TEMPERATURE_OFFSET * factor);

    Serial.print("Ambient: ");
    Serial.print(ambientTemp, 2);
    Serial.print(" C | Object: ");
    Serial.print(objectTemp, 2);
    Serial.println(" C");

    sensor.resetNewData();
  }
}

double Sensor::getObjectTemp() const {
    return objectTemp;
}

double Sensor::getAmbientTemp() const {
    return ambientTemp;
}