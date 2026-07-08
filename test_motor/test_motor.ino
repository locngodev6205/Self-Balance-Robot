// =====================================================================
// TEST TỔNG HỢP TOÀN DIỆN 2 MOTOR (Khắc phục lỗi xung PWM)
// =====================================================================

// ── Chân Motor ────────────────────────────
#define IN1 4   
#define IN2 5   
#define IN3 6   
#define IN4 7   

void setup() {
  Serial.begin(115200);
  delay(2000);

  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);

  // Đảm bảo dừng hẳn
  analogWrite(IN1, 0); analogWrite(IN2, 0);
  analogWrite(IN3, 0); analogWrite(IN4, 0);

  Serial.println("✅ Bắt đầu test Motor (Bản dùng analogWrite chuẩn)!");
}

// Hàm điều khiển motor an toàn (không dùng chung với digitalWrite)
void setMotor(int speedL, int speedR) {
  speedL = constrain(speedL, -255, 255);
  speedR = constrain(speedR, -255, 255);

  // --- Motor Trái ---
  if (speedL > 0) {
    analogWrite(IN1, speedL); 
    analogWrite(IN2, 0);
  } else if (speedL < 0) {
    analogWrite(IN1, 0);   
    analogWrite(IN2, -speedL);
  } else {
    analogWrite(IN1, 0);   
    analogWrite(IN2, 0);
  }

  // --- Motor Phải (Đảo chiều) ---
  if (speedR > 0) {
    analogWrite(IN3, 0);   
    analogWrite(IN4, speedR);
  } else if (speedR < 0) {
    analogWrite(IN3, -speedR); 
    analogWrite(IN4, 0);
  } else {
    analogWrite(IN3, 0);   
    analogWrite(IN4, 0);
  }
}

void loop() {
  int testSpeed = 180; // ~70% tốc độ

  // ════════ TEST MOTOR TRÁI (Motor đang bị lỗi) ════════
  Serial.println("\n--- TẬP TRUNG TEST MOTOR TRÁI ---");
  
  Serial.println("Motor TRÁI quay TIẾN (2s) - Đèn báo...");
  setMotor(testSpeed, 0); 
  delay(2000);
  
  Serial.println("DỪNG (1s)");
  setMotor(0, 0); 
  delay(1000);

  Serial.println("Motor TRÁI quay LÙI (2s) - Xem có chạy không...");
  setMotor(-testSpeed, 0); 
  delay(2000);

  Serial.println("DỪNG (1s)");
  setMotor(0, 0); 
  delay(1000);

  // ════════ TEST ĐIỀU HƯỚNG CẢ 2 ════════
  Serial.println("Cả 2 cùng TIẾN (3s)");
  setMotor(testSpeed, testSpeed); 
  delay(3000);
  setMotor(0, 0); delay(1000);

  Serial.println("Cả 2 cùng LÙI (3s)");
  setMotor(-testSpeed, -testSpeed); 
  delay(3000);
  setMotor(0, 0); delay(1000);

  Serial.println("Xoay TRÁI tại chỗ (2s)");
  setMotor(-testSpeed, testSpeed); 
  delay(2000);
  setMotor(0, 0); delay(1000);

  Serial.println("Xoay PHẢI tại chỗ (2s)");
  setMotor(testSpeed, -testSpeed); 
  delay(2000);
  setMotor(0, 0); delay(1000);

  Serial.println("\n🎉 HOÀN THÀNH BÀI TEST! Lặp lại sau 5 giây...");
  delay(5000);
}
