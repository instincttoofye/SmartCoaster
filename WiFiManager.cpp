#include <WiFiManager.h>
#include "Sensor.h"

void WiFiManager::begin() {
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

void WiFiManager::handleRequest(double ambientTemp, double objectTemp) {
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
}