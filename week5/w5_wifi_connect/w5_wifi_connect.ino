// w5_wifi_connect.ino — T1：STA 连接路由器并打印网络信息
#include <WiFi.h>
#include "secrets.h"

void printWifiInfo() {
  Serial.println("connected!");
  Serial.printf("SSID    : %s\n", WiFi.SSID().c_str());
  Serial.printf("IP      : %s\n", WiFi.localIP().toString().c_str());
  Serial.printf("Subnet  : %s\n", WiFi.subnetMask().toString().c_str());
  Serial.printf("Gateway : %s\n", WiFi.gatewayIP().toString().c_str());
  Serial.printf("DNS     : %s\n", WiFi.dnsIP().toString().c_str());
  Serial.printf("RSSI    : %d dBm\n", WiFi.RSSI());
  Serial.printf("Channel : %d\n", WiFi.channel());
  Serial.printf("MAC     : %s\n", WiFi.macAddress().c_str());
}

void setup()
{
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.printf("Connecting to %s ...\n", WIFI_SSID);

  unsigned long startAttemptTime = millis();

  while(WiFi.status() != WL_CONNECTED && millis() - startAttemptTime < 15000) {
    delay(500);
    Serial.print(".");
  }

  if(WiFi.status() != WL_CONNECTED) {
    Serial.println("Failed to connect.");
    return;
  }
  printWifiInfo();
}

void loop()
{
  delay(1000); // put your main code here, to run repeatedly:
}