# Tuần 5 (14/10 – 20/10/2026): Môi trường lập trình, mô phỏng và bài cổng ra/vào số

Trong lúc chờ nhận PCB và linh kiện, em chuẩn bị công cụ, dựng mạch mô phỏng Kit trên Proteus và viết các
bài đầu tiên theo tài liệu hướng dẫn của Viện. Mạch mô phỏng nối giống hệt Kit nên file `.hex` chạy trên mô
phỏng sẽ nạp thẳng vào bo thật.

## 1. Công cụ

| Việc | Công cụ | Ghi chú |
|------|---------|---------|
| Soạn và biên dịch C | avr-gcc 16.1.0 + avr-libc (cài bằng `scoop install avr-gcc`) | Có thể dùng Microchip Studio, cùng trình biên dịch GCC |
| Build hàng loạt | `firmware/build.ps1` | make bản Windows không đọc được thư mục có dấu như "Đồ án 2" |
| Nạp chip | avrdude + USBasp (hoặc ProgISP 1.72) | Chip chạy 1 MHz nên nạp với `-B 32` |
| Mô phỏng | Proteus 8 | Cách dựng mạch ở [`simulation/README.md`](../../simulation/README.md) |
| Terminal | Hercules / PuTTY | 9600 8N1 |

Build tất cả các bài:

```powershell
cd firmware
powershell -ExecutionPolicy Bypass -File build.ps1
```

Nạp một bài:

```powershell
powershell -ExecutionPolicy Bypass -File build.ps1 -Lab 01_gpio_led -Flash
```

Mặc định build với `F_CPU = 1 MHz` vì chip để fuse xuất xưởng. Nếu sau này ghi fuse dùng thạch anh 8 MHz thì
thêm `-Fcpu 8000000`.

## 2. Thư viện dùng chung

Thay cho file `thu_vien_rieng.h` trong tài liệu mẫu, em tách thành các file nhỏ trong `firmware/common/`:

| File | Nội dung |
|------|----------|
| `board.h` | Phân chân Kit, `F_CPU`, hàm `jtag_tat()` |
| `led7.c/.h` | Hiện chữ số lên LED 7 thanh |
| `nut.c/.h` | Đọc 4 nút, có hàm chống dội |
| `adc.c/.h` | Khởi tạo và đọc ADC |
| `lcd.c/.h` | LCD1602 chế độ 4 bit |
| `uart.c/.h` | USART 9600 8N1 |

## 3. Các bài trong tuần

**[00_kit_test](../../firmware/labs/00_kit_test/main.c)** – đúng đoạn mã ở mục 3.1 của tài liệu hướng dẫn:
`PORTD = 0xAA`, `PORTC = 0x00`. Trên Kit, dãy LED đơn sáng xen kẽ và LED 7 thanh sáng cả "8.". Đây là bài để
kiểm tra lần nạp đầu tiên.

**[01_gpio_led](../../firmware/labs/01_gpio_led/main.c)** – ví dụ 3.2: cứ 0,5 s dải LED đơn dài thêm một LED,
đủ 8 LED thì tắt hết và làm lại; LED 7 thanh đếm 0–9, dấu chấm nhấp nháy. Điểm cần nhớ:

- LED tích cực mức thấp nên dải sáng là các bit 0: `PORTD = 0xFF << dai`.
- Phải gọi `jtag_tat()` đầu tiên, nếu không các thanh a, b, c và dấu chấm (PC5, PC4, PC2, PC3) không sáng.
- Dùng `_delay_ms(500)` của avr-libc thay cho vòng `for` rỗng trong tài liệu mẫu: thời gian trễ được tính từ
  `F_CPU` nên đúng ở cả 1 MHz lẫn 8 MHz, không phụ thuộc mức tối ưu của trình biên dịch.

**[02_button](../../firmware/labs/02_button/main.c)** – ví dụ 3.3: giữ nút Bx thì LED 7 thanh hiện x và sáng
cặp LED thứ x; thả ra thì về 0. Nút nối thẳng xuống GND, R3 kéo lên, nên đọc `PINB` thấy bit 0 là đang nhấn.

## 4. Kết quả mô phỏng

| Bài | Mong đợi | Kết quả trên mô phỏng |
|-----|----------|-----------------------|
| 00_kit_test | LED đơn xen kẽ, 7 thanh "8." | |
| 01_gpio_led | Dải LED dài dần mỗi 0,5 s, 7 thanh đếm 0–9 | |
| 02_button | Giữ B1..B4 hiện 1..4 và cặp LED tương ứng | |

Ảnh chụp mô phỏng lưu ở `simulation/anh/`.
