#include <Wire.h>
#include <math.h>

// Khai báo chân MPU6050 (Giống file test_mpu trước đây)
#define SDA_PIN 9
#define SCL_PIN 8
#define MPU_ADDR 0x68

// ==========================================
// BIẾN TOÀN CỤC CHO BỘ LỌC BÙ (COMPLEMENTARY)
// ==========================================
float angleX = 0;       // Góc nghiêng đã được lọc nhiễu
float gyroXoffset = 0;  // Sai số mặc định của cảm biến Gyro
unsigned long lastTime;

void setup() {
  Serial.begin(115200);
  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(400000); // Tăng tốc độ I2C lên 400kHz để đọc nhanh hơn

  // Đánh thức MPU6050
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0x00);
  Wire.endTransmission(true);

  // Cấu hình tầm đo Gyro (±500°/s) - Thanh ghi 0x1B = 0x08
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x1B);
  Wire.write(0x08);
  Wire.endTransmission(true);

  Serial.println("Đang tính toán sai số cảm biến...");
  Serial.println("!!! LƯU Ý: HÃY GIỮ ROBOT ĐỨNG IM TRÊN MẶT PHẲNG KHOẢNG 2 GIÂY !!!");
  delay(1000);

  // Hiệu chỉnh Gyro (Calibrate)
  long gyroXSum = 0;
  int numSamples = 500;
  for (int i = 0; i < numSamples; i++) {
    gyroXSum += docReg16(0x43);
    delay(2);
  }
  gyroXoffset = (float)gyroXSum / numSamples;
  
  Serial.println("✅ Hoàn tất hiệu chỉnh!");
  Serial.print("Sai số Gyro tính được: "); Serial.println(gyroXoffset);
  delay(1000);
  
  lastTime = micros();
}

// Hàm đọc 2 byte từ 1 thanh ghi bất kỳ
int16_t docReg16(byte reg) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.endTransmission(false);
  Wire.requestFrom((uint8_t)MPU_ADDR, (uint8_t)2, (uint8_t)true);
  return ((int16_t)Wire.read() << 8) | Wire.read();
}

void loop() {
  // 1. Tính thời gian trôi qua (dt - tính bằng giây)
  unsigned long now = micros();
  float dt = (now - lastTime) / 1000000.0;
  lastTime = now;

  // 2. Đọc gia tốc X, Z (để tính góc nghiêng tĩnh)
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom((uint8_t)MPU_ADDR, (uint8_t)6, (uint8_t)true);
  
  int16_t accX = (Wire.read() << 8) | Wire.read();
  Wire.read(); Wire.read(); // Bỏ qua accY không dùng tới
  int16_t accZ = (Wire.read() << 8) | Wire.read();

  // 3. Tính góc từ Gia tốc (Accel Angle)
  // Cân bằng ở điểm nào thì accZ và accX sẽ phụ thuộc vào chiều đặt mạch.
  // Ở đây giả sử robot dựng thẳng đứng thì accZ song song với trọng lực, accX nằm ngang.
  float accelAngleX = atan2(accX, accZ) * 180.0 / PI;

  // 4. Đọc con quay (Gyro) để bắt tốc độ xoay (để tính góc nghiêng động)
  int16_t rawGyroX = docReg16(0x43);
  // Loại bỏ nhiễu tĩnh và chuyển thành độ/giây (Tầm đo ±500°/s => chia 65.5)
  float gyroRateX = (rawGyroX - gyroXoffset) / 65.5;

  // =========================================================
  // 5. BỘ LỌC BÙ (Complementary Filter) - TRÁI TIM CỦA ROBOT
  // Kết hợp Gyro (mượt nhưng trôi) và Accel (nhiễu nhưng không trôi)
  // =========================================================
  angleX = 0.98 * (angleX + gyroRateX * dt) + 0.02 * accelAngleX;

  // 6. In ra màn hình 
  // (Bạn có thể mở Tools -> Serial Plotter để xem đường đồ thị cực mượt)
  // Serial.print("Accel_Angle:"); Serial.print(accelAngleX); Serial.print(",");
  Serial.print("Filtered_Angle:"); Serial.println(angleX);
  
  // Vòng lặp PID thực tế cần chạy cố định khoảng 10ms (100Hz)
  delay(10);
}
