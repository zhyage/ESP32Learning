// w0_board_info.ino — 验证 N16R8：Flash 16MB、PSRAM 8MB
void setup() {
  Serial.begin(115200);
  delay(1500);

  Serial.println("===== ESP32-S3 board info =====");
  Serial.printf("Chip model   : %s\n", ESP.getChipModel());
  Serial.printf("Chip revision: %d\n", ESP.getChipRevision());
  Serial.printf("CPU frequency: %lu MHz\n", (unsigned long)ESP.getCpuFreqMHz());
  Serial.printf("Flash size   : %lu bytes (%.0f MB)\n",
                (unsigned long)ESP.getFlashChipSize(),
                ESP.getFlashChipSize() / 1048576.0);
  Serial.printf("PSRAM size   : %lu bytes (%.0f MB)\n",
                (unsigned long)ESP.getPsramSize(),
                ESP.getPsramSize() / 1048576.0);
  Serial.printf("Free heap    : %lu bytes\n", (unsigned long)ESP.getFreeHeap());
  Serial.printf("SDK version  : %s\n", ESP.getSdkVersion());
  Serial.printf("MAC (efuse)  : %012llX\n", ESP.getEfuseMac());
  Serial.println("期望：Flash=16777216，PSRAM=8388608；PSRAM=0 说明 OPI PSRAM 选错了");
}

void loop() {
  delay(5000);
  Serial.printf("free heap: %lu bytes\n", (unsigned long)ESP.getFreeHeap());
}