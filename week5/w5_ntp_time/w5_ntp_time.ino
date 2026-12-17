#include <WiFi.h>
#include "secrets.h"
#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>
#include <vector>

const int RGB_PIN = 48; // GPIO pin for the RGB LED

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(
    U8G2_R0, U8X8_PIN_NONE, /* clock=SCL */ 9, /* data=SDA */ 8);



void oledPrint(const std::vector<String>& messages) {
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_ncenB14_tr);
    int y = 14;
    for (const auto& message : messages) {
        u8g2.drawStr(0, y, message.c_str());
        y += 14; // Move down for the next line
    }
    u8g2.sendBuffer();
}

void printTime(bool isConnected, const struct tm& timeinfo) {
    if (isConnected) {
        char timeBuf[16];
        char timeBuf2[16];
        strftime(timeBuf, sizeof(timeBuf), "%Y-%m-%d", &timeinfo);

        strftime(timeBuf2, sizeof(timeBuf2), "%H:%M:%S", &timeinfo);
        oledPrint({timeBuf, timeBuf2});

    } else {
        oledPrint({"NTP Failed"});
    }
}

void setup() {
  neopixelWrite(RGB_PIN, 0, 0, 0);        // 先熄灭
  u8g2.begin();
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  Serial.printf("NTP demo start");
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("Connected to WiFi");

  configTzTime("CST-8", "ntp.aliyun.com", "ntp.tencent.com", "pool.ntp.org");
  Serial.println("NTP time configured");

  struct tm timeinfo;
  if (getLocalTime(&timeinfo, 10000)) {
    Serial.println("Time obtained from NTP server:");
    Serial.printf("%04d-%02d-%02d %02d:%02d:%02d\n",
                  timeinfo.tm_year + 1900,
                  timeinfo.tm_mon + 1,
                  timeinfo.tm_mday,
                  timeinfo.tm_hour,
                  timeinfo.tm_min,
                  timeinfo.tm_sec);
    printTime(true, timeinfo);
  } else {
    Serial.println("Failed to obtain time from NTP server");
    printTime(false, timeinfo);
  }

}

void loop() {
    struct tm timeinfo;
    if (getLocalTime(&timeinfo, 100)) {
        Serial.println("Current time:");
        Serial.printf("%04d-%02d-%02d %02d:%02d:%02d\n",
                      timeinfo.tm_year + 1900,
                      timeinfo.tm_mon + 1,
                      timeinfo.tm_mday,
                      timeinfo.tm_hour,
                      timeinfo.tm_min,
                      timeinfo.tm_sec);

        printTime(true, timeinfo);
    }else {
        Serial.println("Failed to obtain time from NTP server");
        String timeStr = "NTP Failed";
        printTime(false, timeinfo);
    }
    delay(1000); // Update every second
}