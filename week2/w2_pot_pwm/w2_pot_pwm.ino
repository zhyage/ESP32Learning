const int POT_PIN = 7;
const int LED_PIN = 4;
const int PWM_FREQ = 5000;
const int PWM_RES  = 8;        // duty 0..255

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
  ledcAttach(LED_PIN, PWM_FREQ, PWM_RES);
}

void loop(){
    int adcValue = analogRead(POT_PIN);
    int duty = map(adcValue, 0, 4095, 0, 255);
    ledcWrite(LED_PIN, duty);

    static unsigned long lastPrintTime = 0;
    if (millis() - lastPrintTime >= 1000) { // 每1秒打印一次
        lastPrintTime = millis();
        Serial.printf("ADC Value: %d, Duty Cycle: %d\n", adcValue, duty);
    }

    delay(100); // 每100毫秒读取一次
}