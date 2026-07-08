// =====================================================
// Đo điện áp đầu ra MP1584 bằng ADC của ESP32-S3
// Cần mạch chia áp: 2 điện trở cùng giá trị
// OUT+ → R1 → GPIO1 → R2 → GND
// =====================================================

#define ADC_PIN 1      // Chân GPIO đọc điện áp
#define TY_SO_CHIA 2.0 // Nếu R1 = R2 thì tỷ số chia = 2

void setup() {
  Serial.begin(115200);
  delay(2000);
  analogReadResolution(12); // ESP32-S3 ADC 12-bit (0–4095)
  Serial.println("Đang đo điện áp MP1584...");
}

void loop() {
  // Đọc ADC (lấy trung bình 20 lần để ổn định hơn)
  long tong = 0;
  for (int i = 0; i < 20; i++) {
    tong += analogReadMilliVolts(ADC_PIN); // Đơn vị: miliVolt
    delay(5);
  }
  float voltTaiPin = (tong / 20.0); // mV tại chân GPIO
  float voltThucTe = voltTaiPin * TY_SO_CHIA / 1000.0; // V thực tế

  Serial.print("Điện áp tại chân GPIO1: ");
  Serial.print(voltTaiPin / 1000.0, 3);
  Serial.print(" V  →  Điện áp thực ra MP1584: ");
  Serial.print(voltThucTe, 2);
  Serial.println(" V");

  if (voltThucTe < 1.0) {
    Serial.println("⚠️  Quá thấp! MP1584 chưa có điện đầu vào.");
  } else if (voltThucTe >= 4.5 && voltThucTe <= 5.5) {
    Serial.println("✅ Hoàn hảo! Đúng 5V — An toàn để cắm vào ESP32.");
  } else if (voltThucTe > 5.5) {
    Serial.println("❌ Quá cao! Không cắm vào ESP32, sẽ cháy chip!");
  } else {
    Serial.println("⚠️  Không phải 5V. Kiểm tra lại R6 trên bo mạch.");
  }

  Serial.println("─────────────────────────────");
  delay(1000);
}
