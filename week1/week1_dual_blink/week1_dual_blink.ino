const int BUTTON_PIN = 5;
const int LED1_PIN = 4;
const int LED2_PIN = 6;


bool lastLed1State = false;
bool lastLed2State = false;

unsigned long lastLed1ChangeMs = 0;
unsigned long lastLed2ChangeMs = 0;

bool globalLedState = false;

int lastButtonState = HIGH;
int stableButtonState = HIGH; 


unsigned long lastChangeMs = 0;

void setup() {
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP); // 按钮另一端接 GND
    Serial.begin(115200);
    Serial.println("dual blink test start");
}

void loop()
{  
   int buttonState = digitalRead(BUTTON_PIN);
   if (buttonState != lastButtonState)
   {
     lastButtonState = buttonState;
     lastChangeMs = millis();
   } 


   if (millis() - lastChangeMs > 50 && buttonState != stableButtonState) { 
        stableButtonState = buttonState; // 更新稳定状态
        if (stableButtonState == LOW) 
        {
            globalLedState = !globalLedState; // 切换 LED 状态
        }
    }

    unsigned long currentTime = millis();
    if (globalLedState) 
    {
        if (currentTime - lastLed1ChangeMs >= 100)
        {
            lastLed1ChangeMs = currentTime;
            lastLed1State = !lastLed1State;
            digitalWrite(LED1_PIN, lastLed1State ? HIGH : LOW);
            Serial.printf("Led1 state: %s\n", lastLed1State ? "ON" : "OFF");
        }

        if (currentTime - lastLed2ChangeMs >= 700)
        {
            lastLed2ChangeMs = currentTime;
        
            lastLed2State = !lastLed2State;
            digitalWrite(LED2_PIN, lastLed2State ? HIGH : LOW);
            Serial.printf("Led2 state: %s\n", lastLed2State ? "ON" : "OFF");
        }
    }
    else
    {
        digitalWrite(LED1_PIN, LOW);
        digitalWrite(LED2_PIN, LOW);
        lastLed1State = false;
        lastLed2State = false;
    }

   
}