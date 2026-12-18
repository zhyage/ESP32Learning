const int POT_PIN = 7;
const int SOIL_PIN = 10;

void setup() {
  Serial.begin(115200);
  delay(1000); // 等待串口初始化完成
  analogReadResolution(12); // 设置ADC分辨率为12位
  analogSetAttenuation(ADC_11db); // 设置ADC衰减为11dB，适用于0-3.3V范围
  Serial.println("Potentiometer and Soil Moisture ADC Reading Example");
}

void loop() {
  int potValue = analogRead(POT_PIN); // 读取电位器的ADC值
  int soilValue = analogRead(SOIL_PIN); // 读取土壤湿度传感器的ADC值


  Serial.printf("%d\n, %d\n", potValue, soilValue);

  delay(500); // 每500毫秒读取一次
}