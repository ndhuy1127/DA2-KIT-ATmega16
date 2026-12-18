# Mô phỏng Kit phát triển AVR trên Proteus 8

Mạch mô phỏng nối đúng theo sơ đồ Kit của Viện (`docs/tuan-02/pinmap.md`), nhờ vậy file `.hex` chạy được trên
Proteus thì nạp vào bo thật cũng chạy y như vậy.

## 1. Linh kiện cần lấy trong Proteus

| Khối trên Kit | Tên trong Proteus | Cách nối |
|---------------|-------------------|----------|
| Vi điều khiển | `ATMEGA16` | |
| 8 LED đơn | `LED-RED` + `RES` 1 kΩ | +5V → điện trở → anode LED, cathode LED → PD0..PD7 (sáng khi chân = 0) |
| LED 7 thanh | `7SEG-COM-ANODE` + 8 × `RES` 1 kΩ | Chân chung → +5V; a = PC5, b = PC4, c = PC2, d = PC1, e = PC0, f = PC6, g = PC7, dp = PC3 |
| Nút B1..B4 | `BUTTON` + `RES` 10 kΩ kéo lên | PB0..PB3; nhấn thì nối xuống GND |
| Biến trở VR1 | `POT-HG` 10 kΩ | Hai đầu nối +5V và GND, con chạy nối PA0 |
| Cảm biến | `LM35` | +Vs → +5V, VOUT → PA1, GND → GND (bấm mũi tên trên linh kiện để đổi nhiệt độ) |
| LCD1602 | `LM016L` | RS = PD6, RW = PD5, E = PD7, D4..D7 = PC4..PC7, D0..D3 để trống |
| UART | `VIRTUAL TERMINAL` | RXD của terminal nối PD1 (TXD), TXD của terminal nối PD0 (RXD); 9600 8N1 |
| Đo Timer | `OSCILLOSCOPE`, `COUNTER TIMER` | Nối vào PD5 (OC1A) ở bài 04 |

Trên Proteus không cần vẽ thạch anh, khối nguồn 7805 hay mạch reset, vì xung nhịp lấy từ thuộc tính của chip
và nguồn được cấp sẵn. Không mô phỏng LED 7 thanh và LCD cùng lúc (trên Kit phải tháo JP2 khi dùng LCD).

## 2. Thuộc tính của ATMEGA16

Bấm đúp vào chip để mở Edit Properties và chỉnh cho giống chip thật trên bo:

| Thuộc tính | Giá trị | Tương ứng trên bo thật |
|------------|---------|------------------------|
| Program File | `firmware/build/<tên bài>.hex` | |
| CKSEL Fuses | `(0001) Int.RC 1MHz` | LFUSE = 0xE1 (xuất xưởng) |
| Clock Frequency | `1MHz` | RC nội |
| JTAGEN | `(0) Programmed` | HFUSE = 0x99, JTAG đang bật |

Để JTAGEN đúng như chip thật để kiểm tra luôn hàm `jtag_tat()`: bài `00_kit_test` (không tắt JTAG) sẽ thiếu
các thanh a, b, c, dot giống hệt trên bo.

## 3. Các bước chạy

1. Build firmware: vào thư mục `firmware`, chạy `powershell -ExecutionPolicy Bypass -File build.ps1`.
2. Mở mạch Proteus, chọn Program File là file `.hex` của bài muốn thử.
3. Bấm Run, quan sát LED, LCD hoặc terminal; đo tần số bằng Counter Timer.
4. Ghi kết quả vào bảng trong `docs/tuan-05`, `docs/tuan-06`, `docs/tuan-07`, `docs/tuan-08` và lưu ảnh chụp
   vào `simulation/anh/`.

File mạch Proteus lưu ở thư mục này với tên `KIT-ATmega16.pdsprj`.
