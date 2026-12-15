/*
  Blink

  Turns an LED on for one second, then off for one second, repeatedly.

  Most Arduinos have an on-board LED you can control. On the UNO, MEGA and ZERO
  it is attached to digital pin 13, on MKR1000 on pin 6. LED_BUILTIN is set to
  the correct LED pin independent of which board is used.
  If you want to know what pin the on-board LED is connected to on your Arduino
  model, check the Technical Specs of your board at:
  https://docs.arduino.cc/hardware/

  modified 8 May 2014
  by Scott Fitzgerald
  modified 2 Sep 2016
  by Arturo Guadalupi
  modified 8 Sep 2016
  by Colby Newman

  This example code is in the public domain.

  https://docs.arduino.cc/built-in-examples/basics/Blink/
*/

// the setup function runs once when you press reset or power the board

// w0_rgb_blink.ino — 板载 WS2812 RGB 灯循环变色（无需电阻、无需第三方库）
// 常见引脚：GPIO48（多数 S3 开发板）；若点不亮，改成 GPIO38（DevKitC-1 v1.1）
#define RGB_PIN 48
int colorIndex = 0;
unsigned long lastChange = 0;

void setup() {
  Serial.begin(115200);
  neopixelWrite(RGB_PIN, 0, 0, 0);        // 先熄灭
  Serial.printf("RGB blink on GPIO%d\n", RGB_PIN);
}

void loop() {

  if (millis() - lastChange > 500) {
    lastChange = millis();
    colorIndex = (colorIndex + 1) % 5;
  }

  switch(colorIndex) {
    case 0:
      neopixelWrite(RGB_PIN, 64, 0, 0);       // 红
      Serial.println("red");
      break;
    case 1:
      neopixelWrite(RGB_PIN, 0, 64, 0);       // 绿
      Serial.println("green");
      break;
    case 2:
      neopixelWrite(RGB_PIN, 0, 0, 64);       // 蓝
      Serial.println("blue");
      break;
    case 3:
      neopixelWrite(RGB_PIN, 64, 64, 64);     // 白
      Serial.println("white");
      break;
    case 4:
      neopixelWrite(RGB_PIN, 0, 0, 0);        // 灭
      Serial.println("off");
      break;
    default:
      break;
  }
}
