// w2_sensors.ino — T3：光敏 + 电容土壤传感器读值 + 两点校准
const int LIGHT_PIN = 2;    // 光敏模块 AO → GPIO2（ADC1_CH1）
const int SOIL_PIN  = 10;   // 土壤传感器 AOUT → GPIO10（ADC1_CH9）

// 两点校准值：先看实测 raw，再把实际测到的值填进来（方向按实测，map 支持反向）
const int LIGHT_DARK_RAW   = 863;      // 遮光时 raw
const int LIGHT_BRIGHT_RAW = 2299;   // 强光时 raw
const int SOIL_DRY_RAW     = 3880;   // 空气中 raw
const int SOIL_WET_RAW     = 566;      // 水中 raw

void setup() {
  Serial.begin(115200);
  delay(1000);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
  Serial.println("sensors start");
}

void loop() {
  int lightRaw = analogRead(LIGHT_PIN);
  int soilRaw  = analogRead(SOIL_PIN);

  int lightPct = map(lightRaw, LIGHT_DARK_RAW, LIGHT_BRIGHT_RAW, 0, 100);
  lightPct = constrain(lightPct, 0, 100);

  int soilPct = map(soilRaw, SOIL_DRY_RAW, SOIL_WET_RAW, 0, 100);
  soilPct = constrain(soilPct, 0, 100);

  Serial.printf("light raw=%4d (%3d%%)   soil raw=%4d (%3d%%)\n",
                lightRaw, lightPct, soilRaw, soilPct);
  delay(500);
}