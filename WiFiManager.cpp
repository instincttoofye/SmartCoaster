#include <WiFiManager.h>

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