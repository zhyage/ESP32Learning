// w0_oled_hello.ino — SSD1306 128x64 显示三行字
#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

// 参数顺序：rotation, reset, clock(SCL), data(SDA)
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(
    U8G2_R0, U8X8_PIN_NONE, /* clock=SCL */ 9, /* data=SDA */ 8);

void setup() {
  Serial.begin(115200);
  u8g2.begin();

  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB14_tr);
  u8g2.drawStr(0, 20, "Hello Week 0");
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawStr(0, 40, "ESP32-S3-N16R8");
  u8g2.drawStr(0, 54, "SSD1306 128x64 I2C");
  u8g2.sendBuffer();

  Serial.println("OLED updated");
}

void loop() {}