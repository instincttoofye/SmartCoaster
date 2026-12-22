#include <Wire.h>
#include <Adafruit_MLX90632.h>
#include <WiFiS3.h>
#include "Config.h"

Adafruit_MLX90632 sensor;
WiFiServer server(80);
double ambientTemp;
double objectTemp;

void setup()
{
  Serial.begin(115200);
  Wire1.begin();
  WiFi.begin(ssid, password);

  if (!sensor.begin(0x3A, &Wire1))
  {
    Serial.println("no sensor dingus");

    while (true)
    {
      delay(100);
    }
  }

  Serial.println("Sensor connected!");

  sensor.setMode(MLX90632_MODE_CONTINUOUS);
  sensor.setRefreshRate(MLX90632_REFRESH_2HZ);
  sensor.resetNewData();

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
  }

  while (WiFi.localIP() == IPAddress(0, 0, 0, 0))
  {
    delay(500);
  }

  Serial.print("Arduino IP: ");
  Serial.println(WiFi.localIP());

  server.begin();
}

void loop()
{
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
  WiFiClient client = server.available();

  if (client && client.available())
  {
    String request = client.readStringUntil('\n');

    Serial.println(request);

    if (request.startsWith("GET /coaster/temp "))
    {
      client.println("HTTP/1.1 200 OK");
      client.println("Content-Type: application/json");
      client.println("Access-Control-Allow-Origin: *");
      client.println("Connection: close");
      client.println();

      client.print("{\"ambientTemp\":");
      client.print(ambientTemp, 2);
      client.print(",\"objectTemp\":");
      client.print(objectTemp, 2);
      client.println("}");
    }
    else
    {
      client.println("HTTP/1.1 404 Not Found");
      client.println("Content-Type: text/plain");
      client.println("Access-Control-Allow-Origin: *");
      client.println("Connection: close");
      client.println();
      client.println("Not Found");
    }

    client.stop();
  }

  delay(10);
}
