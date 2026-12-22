#include "WiFiManager.h"
#include "Config.h"
#include "Sensor.h"

Sensor sensor;
WiFiManager wifiManager;

void setup()
{
  Serial.begin(115200);

  if (!sensor.begin())
  {
    Serial.println("Sensor initialization failed");

    while (true)
    {
      delay(100);
    }
  }
  
  wifiManager.begin();


}

void loop()
{
  sensor.scan();

  wifiManager.handleRequest(sensor.getAmbientTemp(), sensor.getObjectTemp());

  delay(10);
}
