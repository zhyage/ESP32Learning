const int LED_PIN = 4;
const int PWM_FREQ = 5000;
const int PWM_RES = 8;

void setup() {
  Serial.begin(115200);
  delay(1000); // 等待串口初始化完成
  bool ok = ledcAttach(LED_PIN, PWM_FREQ, PWM_RES);
  Serial.println("PWM Fade Example");
}

void loop() {
  // 从0到255逐渐增加亮度
  for (int duty = 0; duty <= 255; duty++) {
    ledcWrite(LED_PIN, duty);
    delay(10); // 每10毫秒增加一次亮度
  }
  
  // 从255到0逐渐减少亮度
  for (int duty = 255; duty >= 0; duty--) {
    ledcWrite(LED_PIN, duty);
    delay(10); // 每10毫秒减少一次亮度
  }
}