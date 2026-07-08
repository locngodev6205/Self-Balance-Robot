// =====================================================
// Test MPU6050 - Đọc thẳng qua Wire
// (Khởi tạo Wire giống hệt Scanner đã chạy được)
// Không cần cài thêm thư viện!
// =====================================================
#include <Wire.h>
#include <math.h>

#define SDA_PIN 9
#define SCL_PIN 8
#define MPU_ADDR 0x68

void setup() {
  Serial.begin(115200);
  delay(2000);

  // Dùng y chang cách Scanner đã chạy được
  Wire.begin(SDA_PIN, SCL_PIN);

  // Đánh thức MPU6050 (mặc định chip đang ngủ, ghi 0x00 vào reg 0x6B)
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B); // Thanh ghi PWR_MGMT_1
  Wire.write(0x00); // Tắt chế độ ngủ
  Wire.endTransmission(true);
  delay(100);

  Serial.println("✅ MPU6050 đã khởi động! Đang đọc dữ liệu...");
}

int16_t docReg16(byte reg) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom((uint8_t)MPU_ADDR, (uint8_t)2, (uint8_t)true);
  return ((int16_t)Wire.read() << 8) | Wire.read();
}

void loop() {
  // Đọc gia tốc (thanh ghi 0x3B đến 0x40)
  float ax = docReg16(0x3B) / 16384.0;
  float ay = docReg16(0x3D) / 16384.0;
  float az = docReg16(0x3F) / 16384.0;

  // Đọc con quay (thanh ghi 0x43 đến 0x48)
  float gx = docReg16(0x43) / 131.0;

  // Tính góc nghiêng
  float gocNghieng = atan2(ax, az) * 180.0 / PI;

  Serial.println("=====================================");
  Serial.print("Gia toc  X: "); Serial.print(ax, 2);
  Serial.print("  Y: ");        Serial.print(ay, 2);
  Serial.print("  Z: ");        Serial.println(az, 2);
  Serial.print("Con quay X: "); Serial.print(gx, 1); Serial.println(" do/s");
  Serial.print("Goc nghieng: "); Serial.print(gocNghieng, 1); Serial.println(" do");

  delay(300);
}
