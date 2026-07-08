# 📚 Lộ Trình Kiến Thức: Dự Án Self-Balance Robot

Để làm thành công một robot tự cân bằng, bạn cần kết hợp kiến thức từ nhiều lĩnh vực: Điện tử, Lập trình, và Lý thuyết điều khiển. Dưới đây là danh sách các kiến thức bạn cần trang bị, được sắp xếp từ cơ bản đến nâng cao.

---

## 1. Kiến Thức Điện Tử Cơ Bản (Hardware & Electronics)

Đây là nền tảng để bạn kết nối linh kiện mà không làm hỏng chúng.

*   **Điện áp, Dòng điện & Công suất:** Hiểu sự khác biệt giữa V (Volt), A (Ampere), W (Watt).
*   **Mạch Nguồn (Power Management):**
    *   Cách mắc pin nối tiếp (tăng áp) và song song (tăng dung lượng).
    *   Nguyên lý hoạt động của mạch giảm áp (Buck Converter - MP1584) để cấp nguồn 5V/3.3V ổn định từ pin 7.4V.
    *   Tụ điện (Capacitor) dùng để lọc nhiễu nguồn như thế nào.
*   **Giao tiếp ngoại vi (Communication Protocols):**
    *   **I2C (Inter-Integrated Circuit):** Cách ESP32 giao tiếp với cảm biến góc nghiêng MPU-6050 (cần 2 dây SDA, SCL).
*   **Điều khiển động cơ (Motor Control):**
    *   Nguyên lý **Cầu H (H-Bridge):** Làm sao DRV8833 đảo chiều dòng điện để motor quay tiến/lùi.
    *   **PWM (Pulse Width Modulation):** Cách băm xung điện áp để điều chỉnh tốc độ quay của motor thay vì chỉ bật/tắt.

---

## 2. Lập Trình Vi Điều Khiển (ESP32 & Arduino/C++)

Bạn sẽ cần viết code để đọc cảm biến và ra lệnh cho motor.

*   **Cơ bản về C/C++:** Biến, hàm, vòng lặp (`for`, `while`), câu lệnh điều kiện (`if/else`).
*   **GPIO (General Purpose Input/Output):** Cách cấu hình các chân của ESP32 làm đầu vào (đọc nút nhấn, đọc encoder) hoặc đầu ra (xuất tín hiệu cho DRV8833).
*   **Vòng lặp Thời gian thực (Real-time Loop):**
    *   **Ngắt ngoài (External Interrupt) [BỎ QUA]:** Chỉ dùng khi robot có động cơ Encoder, phần cứng hiện tại của bạn là N20 thường nên không cần quan tâm phần này.
    *   **Timer / hàm micros():** Bắt buộc phải biết để đảm bảo vòng lặp tính toán PID chạy ở một chu kỳ thời gian cố định (ví dụ: đúng 100 lần mỗi giây - 100Hz). Điều này là yếu tố sống còn cho sự ổn định của robot.
*   **Thư viện (Libraries):** Biết cách cài đặt và sử dụng các thư viện có sẵn (như thư viện I2Cdev và MPU6050 để đọc cảm biến).

---

## 3. Lý Thuyết Điều Khiển (Control Theory) - 🔑 Phần Cốt Lõi

Đây là phần "não bộ" giúp robot không bị ngã. Robot tự cân bằng là một bài toán **con lắc ngược (Inverted Pendulum)**.

### A. Đọc góc nghiêng (Sensor Fusion)
MPU-6050 có 2 cảm biến bên trong:
*   **Gia tốc kế (Accelerometer):** Đo lực hấp dẫn, tính ra góc nghiêng. *Nhược điểm:* Bị nhiễu rung lắc khi robot chạy.
*   **Con quay hồi chuyển (Gyroscope):** Đo tốc độ xoay (độ/giây). *Nhược điểm:* Bị sai số tích lũy theo thời gian (Drift).
👉 **Kiến thức cần học:** **Bộ lọc bù (Complementary Filter)** hoặc **Kalman Filter**. Đây là thuật toán kết hợp dữ liệu từ cả 2 cảm biến trên để tạo ra một góc nghiêng chính xác, mượt mà và không bị trôi. (Thường thì Complementary Filter là đủ dùng và dễ học hơn).

### B. Thuật toán PID (Proportional - Integral - Derivative)
Đây là thuật toán phổ biến nhất để giữ thăng bằng. Bạn phải hiểu rõ 3 thông số:
*   **Kp (Proportional - Tỉ lệ):** Phản ứng với sai số hiện tại. Góc nghiêng càng lớn, lực đẩy motor càng mạnh. (Giúp robot đứng thẳng nhưng sẽ bị dao động).
*   **Kd (Derivative - Đạo hàm):** Phản ứng với tốc độ thay đổi của sai số. Robot ngã càng nhanh, nó càng "hãm" lại. (Giúp giảm dao động, làm robot êm ái hơn).
*   **Ki (Integral - Tích phân):** Phản ứng với sai số tích lũy trong quá khứ. (Giúp robot khử được sai số vĩnh viễn, ví dụ khi trọng tâm robot không hoàn toàn nằm ở giữa).
👉 **Kiến thức cần học:** Cách viết một hàm PID cơ bản bằng C++ và **cách dò thông số (Tuning PID)** bằng tay (chỉnh P trước, sau đó thêm D, cuối cùng thêm I nếu cần).

### C. Cascaded PID (PID Vòng Lặp Kép) - [Nâng cao - TẠM BỎ QUA]
Để robot vừa đứng thăng bằng, vừa di chuyển (tiến/lùi) và giữ vị trí, người ta dùng 2 bộ PID lồng vào nhau (Yêu cầu phần cứng phải có động cơ loại Encoder).
Do robot hiện tại của bạn không gắn Encoder, chúng ta sẽ **chỉ sử dụng một bộ PID Góc (Angle PID)** duy nhất để giữ thăng bằng. Robot có thể sẽ hơi trôi tiến lùi một chút, nhưng vẫn đứng vững được.

---

## 4. Cơ Học & Vật Lý Cơ Bản (Mechanics)

*   **Trọng tâm (Center of Gravity):** Đặt pin (vật nặng nhất) ở đâu? Thường đặt ở dưới thấp gần bánh xe sẽ dễ lập trình thăng bằng hơn, nhưng đặt lên cao thì chuyển động con lắc sẽ chậm lại, dễ điều khiển ở tốc độ chậm.
*   **Độ rơ cơ học (Backlash):** Bánh răng trong hộp giảm tốc N20 luôn có độ rơ nhất định. Điều này tạo ra một "điểm mù" nhỏ mà motor quay nhưng bánh xe chưa quay. Cần lưu ý khi tinh chỉnh PID.

---

> [!TIP]
> **Thứ tự thực hành thực tế cho robot của bạn:**
> 1. ✅ Kiểm tra kết nối ESP32 cơ bản.
> 2. ✅ Điều khiển motor quay tiến lùi, đổi tốc độ bằng PWM qua DRV8833 (Hoàn thành qua file test_motor).
> 3. ✅ Đọc góc nghiêng MPU-6050, lọc nhiễu Complementary Filter (Hoàn thành mượt mà).
> 4. ❌ *Đọc xung Encoder (Bỏ qua vì motor không hỗ trợ).*
> 5. ⏳ **Ghép nối:** Dùng góc nghiêng đưa vào hàm thuật toán PID, xuất PWM ra DRV8833 (Sắp thực hiện).
> 6. ⏳ **Tinh chỉnh (Tuning):** Dò tìm Kp, Ki, Kd cho đến khi robot đứng yên.
