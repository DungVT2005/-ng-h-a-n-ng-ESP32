# ⌚ ESP32 Multifunctional Smart Clock (Đồng Hồ Đa Năng ESP32)

Hệ thống đồng hồ thông minh đa chức năng phát triển trên nền tảng vi điều khiển **ESP32**. Dự án kết hợp theo dõi thời gian thực (đồng bộ NTP), đo các thông số môi trường/sức khỏe (Nhiệt độ, Độ ẩm, Nhịp tim) và tích hợp **Web Server & WebSockets** cho phép giám sát và điều khiển từ xa qua điện thoại/máy tính với độ trễ siêu thấp (<20ms).

---

## 🛠️ Phần cứng sử dụng

| Linh kiện | Vai trò / Chức năng | Giao tiếp / Chân kết nối |
| :--- | :--- | :--- |
| **ESP32 Development Board** | Bộ xử lý trung tâm (Dual-core FreeRTOS) | Wi-Fi / I2C / GPIO |
| **Màn hình LCD 16x2** | Hiển thị thông số thời gian thực | I2C (SDA: 21, SCL: 22) |
| **Cảm biến DHT22** | Đo nhiệt độ & độ ẩm không khí | GPIO 4 |
| **Cảm biến MAX30102** | Đo nhịp tim (BPM) & SPO2 | I2C (SDA: 21, SCL: 22) |
| **Còi chủ động (Buzzer)** | Phát âm thanh báo thức / hết giờ Timer | GPIO 25 |
| **Nút bấm vật lý (Button)** | Chuyển chế độ hiển thị / Tắt chuông | GPIO 33 |

---

## ✨ Các chức năng chính (6 Chế độ hiển thị)

Hệ thống hỗ trợ 6 chế độ hoạt động (Modes), chuyển đổi linh hoạt qua nút bấm vật lý, lệnh Serial hoặc giao diện Web:

*   **Mode 0 (Clock):** Hiển thị giờ, phút, giây và ngày/tháng/năm thực tế (Tự động đồng bộ qua máy chủ thời gian NTP).
*   **Mode 1 (Alarm):** Cài đặt và chờ báo thức theo giờ/phút (`HH:MM`). Phát âm thanh cảnh báo khi đến giờ.
*   **Mode 2 (Timer):** Hẹn giờ đếm ngược theo số phút. Tự động báo chuông và hiển thị cảnh báo khi đếm về `00:00:00`.
*   **Mode 3 (Stopwatch):** Đồng hồ bấm giờ thể thao (Bắt đầu / Dừng / Reset).
*   **Mode 4 (DHT22 Sensor):** Theo dõi Nhiệt độ (°C) và Độ ẩm (%) môi trường xung quanh kèm cảnh báo vượt ngưỡng.
*   **Mode 5 (MAX30102 Sensor):** Đo và hiển thị nhịp tim (BPM) theo thời gian thực với thuật toán lọc nhiễu.

---

## ⚙️ Kiến trúc phần mềm & FreeRTOS

Hệ thống được tối ưu hóa hiệu năng bằng cách phân chia tác vụ trên 2 nhân (Dual-core) của ESP32:
*   **Core 1 (Tác vụ thời gian thực & Cảm biến):** Xử lý vòng lặp đọc MAX30102 (mỗi 20ms), đọc DHT22 (mỗi 2s), cập nhật giao diện LCD và tính toán logic Timer/Alarm.
*   **Core 0 (Tác vụ mạng):** Duy trì Wi-Fi, chạy HTTP Web Server và xử lý kết nối WebSockets bất đồng bộ (Asynchronous) => **Đảm bảo truyền dữ liệu lên Web liên tục mà không làm giật lag hay sai lệch cảm biến nhịp tim ở Core 1.**

---

## 🚀 Hướng dẫn cài đặt & Khởi chạy

### 1. Cài đặt thư viện (PlatformIO)
Đảm bảo file `platformio.ini` của bạn có đầy đủ các dependencies sau:
```ini
lib_deps =
    adafruit/DHT sensor library
    adafruit/Adafruit Unified Sensor
    sparkfun/SparkFun MAX3010x Pulse and Proximity Sensor Library
    marcoschwartz/LiquidCrystal_I2C
    mathieucarbou/ESPAsyncWebServer
    mathieucarbou/AsyncTCP

Mở file main.cpp, tìm hàm setup() và thay đổi tên Wi-Fi cùng Mật khẩu của bạn
wifi.connect("Ten_WiFi_Cua_Ban", "Mat_Khau_WiFi");

Cách 1: Điều khiển qua Web Dashboard từ xa (Khuyên dùng)
Mở trình duyệt Web trên Điện thoại hoặc Máy tính (đang kết nối cùng mạng Wi-Fi với ESP32).

Nhập địa chỉ IP của ESP32 vào thanh địa chỉ (Ví dụ: http://192.168.1.50). Giao diện Dark Mode Dashboard sẽ xuất hiện.

Thao tác trên Web:

Xem dữ liệu: Thời gian, nhiệt độ, độ ẩm và nhịp tim được cập nhật trực tiếp từng giây (Real-time).

Đổi chế độ: Nhấn các nút từ [0. Xem Giờ] đến [5. Nhịp Tim], màn hình LCD trên mạch sẽ lập tức đồng bộ theo.

Cài báo thức: Nhập HH:MM (ví dụ 07:30) vào ô Báo thức -> Nhấn [Đặt Báo Thức].

Cài hẹn giờ: Nhập số phút (ví dụ 15) vào ô Timer -> Nhấn [Bắt đầu Timer].

Bấm giờ Stopwatch: Nhấn phím [Bắt đầu / Dừng (B)] hoặc [Reset (R)].

Tắt chuông: Nhấn nút đỏ nút [🔕 TẮT CHUÔNG / ALARM (S)] khi còi đang kêu.

Cách 2: Điều khiển trực tiếp qua Nút bấm & Serial Monitor
Nút bấm vật lý (Pin 33):

Nhấn đơn (Click): Tắt chuông báo thức / Timer khi đang kêu.

Nhấn giữ (Hold): Chuyển tiếp qua lại giữa 6 chế độ hiển thị trên LCD.

Bàn phím lệnh Serial Monitor:
M0 -> M5	Chuyển trực tiếp sang chế độ Mode 0 đến Mode 5
s hoặc S	Tắt chuông còi báo thức / Hết giờ Timer
c / d	Kiểm tra giờ báo thức đang cài (c) / Xóa báo thức (d)
HH:MM	Đặt báo thức mới (Chỉ dùng khi đang ở Mode 1)
<Số phút>	Đặt số phút đếm ngược Timer (Chỉ dùng khi đang ở Mode 2)
b / r	Bắt đầu hoặc Dừng Stopwatch (b) / Reset về 0 (r)

Cách 3: Điều khiển từ xa qua Internet bằng MQTT (Dùng mạng 4G/WAN)
Để giám sát nhiệt độ nhà cửa và điều khiển đồng hồ từ bất cứ đâu trên thế giới:

Tải ứng dụng IoT MQTT Panel (hoặc ứng dụng MQTT bất kỳ) trên điện thoại.

Thêm một kết nối mới tới Broker:

Broker address: broker.emqx.io

Port: 1883

Cấu hình các Bảng điều khiển (Panels) lắng nghe và gửi lệnh theo danh sách Topic dưới đây (Lưu ý thay YOUR_PREFIX bằng tiền tố riêng của bạn để bảo mật):
Tên Panel trên AppLoại Panel (Widget)Chức năng (Topic)Định dạng Dữ liệu (Payload)Nhiệt độ (°C)Gauge / Line GraphLắng nghe: YOUR_PREFIX/tempSố thập phân (VD: 28.5)Độ ẩm (%)Gauge / Line GraphLắng nghe: YOUR_PREFIX/humSố thập phân (VD: 65.0)Nhịp tim (BPM)Text / GaugeLắng nghe: YOUR_PREFIX/bpmSố thập phân (VD: 75.2)Khung Nhập LệnhText InputGửi lệnh: YOUR_PREFIX/commandChuỗi lệnh (Xem bảng lệnh bên dưới)Nút Tắt ChuôngButtonGửi lệnh: YOUR_PREFIX/commandBật/Tắt gửi chữ: s