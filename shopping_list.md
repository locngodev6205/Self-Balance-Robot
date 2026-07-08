# 🛒 Danh Sách Linh Kiện — Self-Balance Robot

## Linh Kiện Chính

| # | Linh kiện | SL | Chức năng | Từ khóa Shopee |
|---|-----------|:--:|-----------|----------------|
| 1 | ESP32-S3 DevKit | 1 | Bộ não chính — xử lý PID, đọc cảm biến, điều khiển motor, WiFi/BLE | `esp32-s3` |
| 2 | MPU-6050 | 1 | Cảm biến gia tốc + con quay hồi chuyển — đo góc nghiêng robot | `mpu6050` |
| 3 | DRV8833 Module | 1 | Driver motor kép — điều khiển 2 motor DC qua tín hiệu PWM | `module DRV8833 motor driver` |
| 4 | Motor N20 6V 155rpm | 2 | Động cơ di chuyển | `động cơ giảm tốc N20 6V 155rpm` |

---

## Nguồn Điện

| # | Linh kiện | SL | Chức năng | Từ khóa Shopee |
|---|-----------|:--:|-----------|----------------|
| 5 | Pin NCR18650 | 2 | Nguồn năng lượng chính (2 viên nối tiếp = 7.4V) | `pin 18650 NCR` hoặc `pin lithium 18650` |
| 6 | Hộp pin 18650 2S (nối tiếp) | 1 | Giữ 2 viên pin nối tiếp | `hộp pin 18650 2 viên nối tiếp` hoặc `battery holder 18650 2S` |
| 7 | MP1584 Buck Converter **Đen 5V** | 1 | Hạ áp 7.4V → 5V cấp nguồn cho ESP32-S3 | `mạch giảm áp MP1584` → chọn **Đen 5V** |
| 8 | Công tắc nguồn mini | 1 | Bật/tắt robot | `công tắc gạt SS12D00` hoặc `toggle switch mini` |

---

## Cơ Khí & Kết Cấu

| # | Linh kiện | SL | Chức năng | Từ khóa Shopee |
|---|-----------|:--:|-----------|----------------|
| 9 | Bracket motor N20 | 2 | Giá đỡ gắn motor lên khung robot | `giá đỡ động cơ N20` |
| 10 | Bánh xe 42x19mm | 2 | Bánh xe di chuyển | `bánh xe N20 42mm` hoặc `bánh xe robot mini` |
| 11 | PCB đục lỗ 4x6cm | 3 | Khung robot 3 tầng — hàn linh kiện | `board PCB 4x6` hoặc `mạch đục lỗ 4x6` |
| 12 | Spacer nylon M3 25mm | 8 | Trụ đỡ cách 3 tầng PCB | `trụ đỡ nylon M3 25mm` |
| 13 | Ốc nylon M3 | 16 | Bắt vít trụ đỡ | `ốc nylon M3` |

---

## Linh Kiện Phụ

| # | Linh kiện | SL | Chức năng | Từ khóa Shopee |
|---|-----------|:--:|-----------|----------------|
| 14 | Tụ gốm 100nF (0.1µF) | 3–5 | Lọc nhiễu switching cho ESP32, MPU6050 | `tụ gốm 100nF` hoặc `tụ 104` |
| 15 | Tụ điện phân 470µF 16V | 1–2 | Ổn định nguồn, chống sụt áp khi motor kéo tải | `tụ hóa 470uF 16V` |
| 16 | Header pin đực 2.54mm | 2 thanh | Cắm ESP32 + module lên PCB | `header pin 2.54mm` |
| 17 | Header pin cái 2.54mm | 2 thanh | Đế cắm trên PCB cho ESP32 | `header pin cái 2.54mm` |
| 18 | Dây điện đơn (nhiều màu) | 1 bộ | Nối dây giữa các module/tầng PCB | `dây điện đơn 0.5mm` hoặc `dây cắm breadboard` |
| 19 | Module sạc TP5100 2S | 1 | Sạc 2 viên 18650 nối tiếp (8.4V) | `TP5100 sạc 2S` |

---

## Sơ Đồ Nguồn Điện

```
┌─────────────────────┐
│  2× Pin 18650       │
│  (nối tiếp 7.4V)    │
│                     │
│  ⊕──[Công tắc]──┬──┤
└─────────────────┼──┘
                  │
       ┌──────────┼──────────┐
       │          │          │
       ▼          │          ▼
 ┌───────────┐    │    ┌──────────┐
 │ MP1584    │    │    │ DRV8833  │
 │ → 5V      │    │    │ VM=7.4V  │
 └─────┬─────┘    │    └────┬─────┘
       │          │         │
       ▼          │         ▼
 ┌───────────┐    │    ┌──────────┐
 │ ESP32-S3  │    │    │ 2× Motor │
 │ MPU-6050  │    │    │ N20 6V   │
 └───────────┘    │    └──────────┘
                  │
                GND chung
```

---

## Tổng Chi Phí Ước Tính

| # | Linh kiện | Giá ước tính |
|---|----------|-------------|
| 1 | ESP32-S3 DevKit | ~90.000 – 150.000 |
| 2 | MPU-6050 | ~15.000 – 25.000 |
| 3 | DRV8833 Module | ~15.000 – 30.000 |
| 4 | Motor N20 6V 155rpm (Không Encoder) ×2 | ~**100.000 – 160.000** |
| 5–6 | Pin 18650 ×2 + Hộp pin 2S | ~80.000 – 120.000 |
| 7 | MP1584 Đen 5V | ~10.000 – 15.000 |
| 8 | Công tắc nguồn | ~5.000 |
| 9–13 | Cơ khí (bracket, bánh xe, PCB, spacer, ốc) | ~50.000 – 80.000 |
| 14–19 | Linh kiện phụ (tụ, header, dây, TP5100) | ~40.000 – 60.000 |
| | **Tổng cộng** | **~500.000 – 730.000 VNĐ** |

> [!NOTE]
> Giá có thể thay đổi tùy shop. Nên mua chung 1 shop để tiết kiệm phí ship.

---

## 📌 Thêm Vào Sau — Tính Năng Tránh Vật Cản

> [!TIP]
> Các linh kiện dưới đây **không cần mua ngay**. Khi robot đã tự cân bằng ổn định, mua thêm để bổ sung tính năng tránh vật cản.

| # | Linh kiện | SL | Chức năng | Từ khóa Shopee |
|---|-----------|:--:|-----------|----------------|
| A1 | Cảm biến siêu âm US-020 | 1 | Đo khoảng cách — tránh vật cản | `cảm biến siêu âm US-020` |
| A2 | Điện trở 1kΩ + 2kΩ | 1 mỗi | Voltage divider bảo vệ GPIO ESP32 (nếu US-020 bản 5V) | `bộ điện trở 1/4W` |

---

## 🤖 Nâng Cấp AI (Tùy Chọn)

> [!TIP]
> Đây là giải pháp "Sinh viên", biến mạch rẻ tiền thành mắt thần AI (Slave) để cấp tín hiệu cho não chính ESP32-S3 (Master).

| # | Linh kiện | SL | Chức năng | Từ khóa Shopee |
|---|-----------|:--:|-----------|----------------|
| AI1 | ESP32-CAM (OV2640) | 1 | "Mắt thần" chạy AI nhận diện và gửi lệnh UART (TX/RX) về cho ESP32-S3 | `esp32-cam` |
| AI2 | Module USB-TTL (CH340G / CP2102) | 1 | Để cắm vào máy tính nạp code cho ESP32-CAM (do nó không có sẵn cổng USB) | `mạch nạp ch340g` hoặc `cp2102` |
