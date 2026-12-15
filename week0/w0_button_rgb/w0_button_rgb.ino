// w0_button_led.ino — 按钮切换 LED，带消抖，不使用 delay()
#define RGB_PIN 48
const int BTN_PIN = 5;
const unsigned long DEBOUNCE_MS = 30;

bool ledState = false;
int lastReading = HIGH;   // 内部上拉：未按下 = HIGH
int stableState = HIGH;
unsigned long lastChangeMs = 0;

void setup() {
//   pinMode(LED_PIN, OUTPUT);
  pinMode(BTN_PIN, INPUT_PULLUP);   // 按钮另一端接 GND
  neopixelWrite(RGB_PIN, 0, 0, 0);        // 先熄灭
//   digitalWrite(LED_PIN, LOW);
  Serial.begin(115200);
  Serial.println("button test start");
}

void loop() {
  int reading = digitalRead(BTN_PIN);

  if (reading != lastReading) {          // 电平抖动，重新计时
    lastChangeMs = millis();
    lastReading = reading;
  }

  if (millis() - lastChangeMs > DEBOUNCE_MS && reading != stableState) {
    stableState = reading;               // 稳定超过 30ms，认定为有效变化
    int butIoV = digitalRead(BTN_PIN);
    Serial.println(butIoV);
    if (stableState == LOW) {            // 按下
      ledState = !ledState;
    //   digitalWrite(LED_PIN, ledState);
      neopixelWrite(RGB_PIN, 0, 64, 0);       // 绿
      Serial.println("green");
      Serial.printf("pressed: LED %s\n", ledState ? "ON" : "OFF");
    }
    else
    {
      neopixelWrite(RGB_PIN, 0, 0, 0);        // 熄灭
      Serial.println("off");
    }
  }
}