const int BUTTON_PIN = 5;
const int LED_PIN = 4;

bool lastLedState = false;
int lastButtonState = HIGH;
int stableButtonState = HIGH; 


unsigned long lastChangeMs = 0;


void setup() {
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP); // 按钮另一端接 GND
//   pinMode(BUTTON_PIN, INPUT); // 按钮另一端接 3.3V
  Serial.begin(115200);
  Serial.println("button test start");
}

void loop() {
    // button control LET
  int buttonState = digitalRead(BUTTON_PIN);

  if (buttonState != lastButtonState) { // 检测到按钮状态变化
    lastChangeMs = millis(); // 记录变化时间
    lastButtonState = buttonState; // 更新上一次按钮状态
  }

  unsigned long currentTime = millis();
  if (currentTime - lastChangeMs > 50 && buttonState != stableButtonState) { // 超过50ms，认为状态稳定

    stableButtonState = buttonState; // 更新稳定状态
    if (buttonState == LOW) { // 按钮按下
    lastLedState = !lastLedState; // 切换 LED 状态
    digitalWrite(LED_PIN, lastLedState ? HIGH : LOW);
    Serial.printf("------\n");
    Serial.printf("Button pressed: LED %s\n", lastLedState ? "ON" : "OFF");
    Serial.printf("++++++\n");
    }
  }

    // button float

    // unsigned long currentTime = millis();
    // if (currentTime - lastChangeMs > 100) { // 超过100ms
    //     printf("Button state: %s\n", digitalRead(BUTTON_PIN) == HIGH ? "HIGH" : "LOW");
    //     lastChangeMs = currentTime;

    // }

}


