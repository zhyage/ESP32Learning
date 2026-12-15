// w0_wifi_scan.ino — 验证射频正常，不需要接任何电路
#include <WiFi.h>

void setup() {
  Serial.begin(115200);
  delay(1500);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();

  Serial.println("scanning Wi-Fi (2-5s)...");
  int n = WiFi.scanNetworks();            // 同步扫描，会阻塞
  Serial.printf("found %d networks:\n", n);
  Serial.println("No.  SSID                              RSSI  CH  SEC");
  for (int i = 0; i < n; i++) {
    Serial.printf("%2d   %-32s  %4d  %3d  %s\n",
                  i + 1,
                  WiFi.SSID(i).c_str(),
                  WiFi.RSSI(i),
                  WiFi.channel(i),
                  (WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? "open" : "enc");
  }
  WiFi.scanDelete();
}

void loop() {}