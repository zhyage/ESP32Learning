const int BUTTON_PIN = 5;

int lastButtonState = HIGH;
int stableButtonState = HIGH;
struct ButtonInfo {
    bool isPressed;
    bool longPressFired;
    unsigned long pressedTime;
};

ButtonInfo buttonInfo = {false, false, 0};
  unsigned long lastChangeMs = 0;

void setup() {
  pinMode(BUTTON_PIN, INPUT_PULLUP); // 按钮另一端接 GND
  Serial.begin(115200);
  Serial.println("button test start");
}

void loop() {
  int buttonState = digitalRead(BUTTON_PIN);



  if (buttonState != lastButtonState) { // 检测到按钮状态变化
    lastButtonState = buttonState; // 更新上一次按钮状态
    lastChangeMs = millis(); // 记录变化时间
  }

  unsigned long currentTime = millis();
  if (currentTime - lastChangeMs > 50 && buttonState != stableButtonState) { // 超过50ms，认为状态稳定
    stableButtonState = buttonState; // 更新稳定状态
    if (buttonState == LOW) { // 按钮按下
      Serial.printf("------\n");
      Serial.printf("Button pressed\n");
      Serial.printf("++++++\n");
      buttonInfo.isPressed = true;
      buttonInfo.longPressFired = false;
      buttonInfo.pressedTime = currentTime;
    }else{
        Serial.printf("------\n");
        Serial.printf("Button released\n");
        Serial.printf("++++++\n");
        buttonInfo.isPressed = false; // 重置状态
        buttonInfo.longPressFired = false; // 重置长按状态
    }
  }

  if (buttonInfo.isPressed 
    && (currentTime - buttonInfo.pressedTime >= 1000) 
    && !buttonInfo.longPressFired
    && buttonState == LOW) { // 按钮按下超过1秒且未触发长按事件
    Serial.printf("------\n");
    Serial.printf("Button long pressed\n");
    Serial.printf("++++++\n");
    buttonInfo.isPressed = false; // 重置状态，避免重复打印
    buttonInfo.longPressFired = true; // 标记长按已触发
  }



}