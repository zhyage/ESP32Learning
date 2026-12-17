#include <WiFi.h>
#include "secrets.h"
#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>


const unsigned long CHECK_INTERVAL = 2000; // 2 seconds
const unsigned long RETRY_INTERVAL = 5000;  // 5 seconds

const int RGB_PIN = 48; // GPIO pin for the RGB LED

unsigned long lastCheckMs = 0;
unsigned long lastRetryMs = 0;
bool wasConnected = false;

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(
    U8G2_R0, U8X8_PIN_NONE, /* clock=SCL */ 9, /* data=SDA */ 8);


void oledPrint(bool isConnected, const String& ipAddress) {
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_ncenB14_tr);
    if (isConnected) {
        u8g2.drawStr(0, 20, "WiFi Connected");
        u8g2.setFont(u8g2_font_6x10_tf);
        u8g2.drawStr(0, 40, ("IP: " + ipAddress).c_str());
    } else {
        u8g2.drawStr(0, 20, "WiFi Disconnected");
    }
    u8g2.sendBuffer();
}

void setup() {
  neopixelWrite(RGB_PIN, 0, 0, 0);        // 先熄灭
  u8g2.begin();
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.printf("wifi reconnect demo start");

  oledPrint(false, "");
  lastRetryMs = millis();
}



void loop()
{

    unsigned long currentTime = millis();

    // check wifi

    if (currentTime - lastCheckMs >= CHECK_INTERVAL) {
        lastCheckMs = currentTime;

        bool isConnected = (WiFi.status() == WL_CONNECTED);

        if (isConnected && !wasConnected) {
            Serial.println("WiFi connected!");
            // print wifi info
            Serial.print("IP Address: ");
            Serial.println(WiFi.localIP());
            Serial.print("Subnet Mask: ");
            Serial.println(WiFi.subnetMask());
            Serial.print("Gateway IP: ");
            Serial.println(WiFi.gatewayIP());
            Serial.print("DNS IP: ");
            Serial.println(WiFi.dnsIP());
            Serial.print("RSSI: ");
            Serial.println(WiFi.RSSI());
            Serial.print("Channel: ");
            Serial.println(WiFi.channel());
            
            wasConnected = true;
            neopixelWrite(RGB_PIN, 64, 0, 0); // green
            oledPrint(true, WiFi.localIP().toString());
        } else if (!isConnected && wasConnected) {
            Serial.println("WiFi disconnected!");
            wasConnected = false;
            neopixelWrite(RGB_PIN, 0, 64, 0); // red
            oledPrint(false, "");
        }
    }

    // retry wifi
    if (currentTime - lastRetryMs >= RETRY_INTERVAL) {
        lastRetryMs = currentTime;

        if (WiFi.status() != WL_CONNECTED) {
            Serial.println("Attempting to reconnect to WiFi...");
            WiFi.disconnect();
            WiFi.begin(WIFI_SSID, WIFI_PASS);
        }
    }
}
