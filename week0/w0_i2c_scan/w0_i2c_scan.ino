// w0_i2c_scan.ino — 扫描 I2C 总线，SSD1306 常见地址 0x3C（少数 0x3D）
#include <Wire.h>

const int I2C_SDA = 8;
const int I2C_SCL = 9;

void setup() {
  Serial.begin(115200);
  delay(1500);                       // 等 USB CDC 枚举
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(100000);             // 先 100kHz 求稳

  Serial.printf("I2C scan (SDA=%d, SCL=%d)...\n", I2C_SDA, I2C_SCL);
  int found = 0;
  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.printf("found device at 0x%02X\n", addr);
      found++;
    }
  }
  if (found == 0) {
    Serial.println("no device found. 依次检查：");
    Serial.println("1) VCC/GND 是否接对，模块是否 3.3V");
    Serial.println("2) SDA/SCL 是否接反");
    Serial.println("3) 模块是否有上拉电阻（没有则外接 4.7k 到 3V3）");
  } else {
    Serial.printf("total %d device(s)\n", found);
  }
}

void loop() {}