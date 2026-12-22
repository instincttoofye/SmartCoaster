#include <WiFiS3.h>
#include "Config.h"
#include "Sensor.h"

//Adafruit_MLX90632 sensor;
Sensor sensor;
WiFiServer server(80);
//double ambientTemp;
//double objectTemp;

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
  
  WiFi.begin(ssid, password);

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
  sensor.scan();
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
      client.print(sensor.getAmbientTemp(), 2);
      client.print(",\"objectTemp\":");
      client.print(sensor.getObjectTemp(), 2);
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
