#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "secrets.h"
#include <U8g2lib.h>
#include <Wire.h>
#include <vector>

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(
    U8G2_R0, U8X8_PIN_NONE, /* clock=SCL */ 9, /* data=SDA */ 8);

const char* WEATHER_URL = "http://t.weather.itboy.net/api/weather/city/101020100";


void oledPrint(const std::vector<String>& messages) {
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_ncenB08_tr);
    int y = 8;
    for (const auto& message : messages) {
        u8g2.drawStr(0, y, message.c_str());
        y += 8; // Move down for the next line
    }
    u8g2.sendBuffer();
}

void printWeatherInfo(const String& payload){

    if (!payload.isEmpty()) {
        Serial.println("Received payload:");
        Serial.println(payload);

        // 解析 JSON 数据
        JsonDocument doc;
        DeserializationError error = deserializeJson(doc, payload);

        if (error) {
            Serial.print(F("deserializeJson() failed: "));
            Serial.println(error.f_str());
            return;
        }

        // 提取天气信息
        const char* city = doc["cityInfo"]["city"];
        const char* date = doc["data"]["forecast"][0]["ymd"];
        const char* week = doc["data"]["forecast"][0]["week"];
        const char* type = doc["data"]["forecast"][0]["type"];
        const char* high = doc["data"]["forecast"][0]["high"];
        const char* low = doc["data"]["forecast"][0]["low"];

        Serial.printf("City: %s\n", city);
        Serial.printf("Date: %s (%s)\n", date, week);
        Serial.printf("Weather: %s\n", type);
        Serial.printf("Temperature: %s ~ %s\n", low, high);

        std::vector<String> messages;
        messages.push_back(String(date));
        // messages.push_back( String(city) + " " + String(week));
        // messages.push_back("Weather: " + String(type));
        messages.push_back("Temperature: " + String(low) + " ~ " + String(high));

        oledPrint(messages);
    } else {
        Serial.println("Received empty payload.");
        oledPrint({"No data received"});
    }
}


void setup() {
  Serial.begin(115200);
  u8g2.begin();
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
  Serial.println("Connected to WiFi");
}

void loop()
{
    HTTPClient http;
    http.setTimeout(5000); // 设置超时时间为 5 秒
    http.begin(WEATHER_URL);

    int httpCode = http.GET();
    Serial.printf("HTTP GET code: %d\n", httpCode);

    if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();

        printWeatherInfo(payload);
    } else {
        Serial.printf("HTTP GET failed, error: %s\n", http.errorToString(httpCode).c_str());
        printWeatherInfo(""); // 显示错误信息
    }
    http.end(); // 释放资源
    delay(10000); 
}