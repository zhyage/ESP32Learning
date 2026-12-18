const int POT_PIN = 7;

void setup() {
  Serial.begin(115200);
  delay(1000); // 等待串口初始化完成
  analogReadResolution(12); // 设置ADC分辨率为12位
  analogSetAttenuation(ADC_11db); // 设置ADC衰减为11dB，适用于0-3.3V范围
  Serial.println("Potentiometer ADC Reading Example");

}

void loop() {
  int adcValue = analogRead(POT_PIN); // 读取电位器的ADC值
  float voltage = (adcValue / 4095.0) * 3.3; // 将ADC值转换为电压（假设使用3.3V参考电压）
  int mv = analogReadMilliVolts(POT_PIN); // 读取电位器的电压值（毫伏）
  float percentage = (adcValue / 4095.0) * 100; // 将ADC值转换为百分比
  
  Serial.printf("ADC Value: %d, Voltage: %.2f V, Millivolts: %d mV, Percentage: %.2f%%\n", adcValue, voltage, mv, percentage);
  
  delay(200); // 每200毫秒读取一次
}