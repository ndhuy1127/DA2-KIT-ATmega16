# Tuần 7 (28/10 – 03/11/2026): ADC, LCD1602 và UART

## 1. Bài 05 – Đo điện áp biến trở, hiển thị LCD

Mã nguồn: [`firmware/labs/05_adc_lcd/main.c`](../../firmware/labs/05_adc_lcd/main.c)

Theo ví dụ 3.4 của tài liệu hướng dẫn: ADC liên tục đo điện áp ở ADC0 (PA0, con chạy VR1), LCD hiện

```
Test ADC & LCD
ADC0:0512 2500mV
```

**Cấu hình ADC** (`common/adc.c`):

| Thanh ghi | Bit | Giá trị | Ý nghĩa |
|-----------|-----|---------|---------|
| `ADMUX` | REFS1:0 | 01 | Tham chiếu AVCC = 5 V (AREF có tụ 100 nF) |
| | ADLAR | 0 | Kết quả căn phải, đọc `ADCW` ra 0..1023 |
| | MUX4:0 | kênh | 0 = PA0 (VR1), 1 = PA1 (LM35) |
| `ADCSRA` | ADEN | 1 | Bật ADC |
| | ADPS2:0 | 011 | Chia 8: 1 MHz / 8 = 125 kHz (nằm trong 50–200 kHz) |
| | ADSC | 1 | Bắt đầu đo; phần cứng xóa về 0 khi đo xong |

Một lần đo mất 13 chu kỳ ADC = 104 µs. Đổi ra điện áp: `mV = ADC × 5000 / 1024`, phải tính bằng số 32 bit vì
`1023 × 5000` vượt quá 65 535. Tài liệu mẫu dùng hệ số chia 128 vì viết cho 8 MHz; ở 1 MHz chia 128 chỉ còn
7,8 kHz, chậm hơn mức khuyến nghị.

**LCD chế độ 4 bit** (`common/lcd.c`): RS = PD6, RW = PD5 (luôn 0), E = PD7, D4–D7 = PC4–PC7. Mỗi byte gửi
hai lần 4 bit, nửa cao trước. Chuỗi khởi tạo: chờ > 40 ms, gửi nửa byte 0x3 ba lần, gửi 0x2 để vào chế độ 4
bit, rồi các lệnh 0x28 (4 bit, 2 dòng, 5×8), 0x08, 0x01 (xóa, chờ 2 ms), 0x06, 0x0C. Địa chỉ ô: dòng 1 là
0x80 + cột, dòng 2 là 0xC0 + cột.

Khi chạy bài có LCD phải **tháo JP2**, vì LED 7 thanh cũng nằm trên PORTC; PC4, PC5 còn là chân JTAG nên phải
tắt JTAG trước khi khởi tạo LCD.

## 2. Bài 06 – Giao tiếp máy tính qua UART-USB

Mã nguồn: [`firmware/labs/06_uart/main.c`](../../firmware/labs/06_uart/main.c)

Theo ví dụ 3.5: UART 9600 baud, 8 bit, không chẵn lẻ, 1 stop, mỗi giây gửi lên máy tính

```
Nguyen Duc Huy, 20233448, K68
Truong Dien - Dien tu, DHBK Ha Noi
```

LCD hiện hai dòng này và cứ 1 s dịch cả màn hình sang trái một ô (lệnh 0x18). Ký tự máy tính gửi xuống được
gửi trả lại (echo) để thử chiều nhận.

**Tính UBRR ở 1 MHz:**

| Chế độ | Công thức | UBRR | Baud thật | Sai số |
|--------|-----------|-----:|----------:|-------:|
| Thường | F_CPU / (16 × 9600) − 1 = 5,51 | 6 | 8 929 | −7 % |
| U2X = 1 | F_CPU / (8 × 9600) − 1 = 12,02 | 12 | 9 615 | +0,16 % |

UART chịu được sai số khoảng ±2 %, nên ở 1 MHz bắt buộc bật U2X. Thanh ghi `UCSRC` dùng chung địa chỉ với
`UBRRH`, khi ghi `UCSRC` phải đặt bit `URSEL = 1`.

Nối dây: cắm module FT232RL vào J8 (chỉnh jumper module ở 5 V). TXD (PD1) đi qua R14 tới chân RX của module,
RXD (PD0) nhận từ chân TX qua R15. Mở terminal trên máy tính đúng cổng COM, 9600 8N1.

## 3. Kết quả mô phỏng

| Bài | Mong đợi | Kết quả |
|-----|----------|---------|
| 05_adc_lcd | Xoay VR1: ADC 0 → 1023, điện áp 0 → 4995 mV | |
| 06_uart | Terminal nhận hai dòng mỗi giây, echo đúng ký tự gõ | |
