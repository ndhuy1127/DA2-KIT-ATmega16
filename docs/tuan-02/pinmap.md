# Tuần 2 (23/09 – 29/09/2026): Phân tích Kit của Viện, phân chân và chọn linh kiện

Tuần này em lên phòng D8-705 lấy tài liệu kỹ thuật của Kit (sơ đồ nguyên lý, mạch in, bảng linh kiện) và
phân tích từng khối. Bảng phân chân dưới đây lấy đúng theo sơ đồ của Viện; nó cũng là nội dung của
`firmware/common/board.h` và được dùng khi vẽ lại schematic trên KiCad.

## 1. Bảng phân chân ATmega16A (DIP-40) trên Kit

| Chân | Tên | Nối tới trên Kit | Dùng trong đồ án | Ghi chú |
|-----:|-----|------------------|------------------|---------|
| 1 | PB0 / T0 | Nút B1 (in "PB1"), R3, J4.1 | Nút tăng ngưỡng | Nhấn = 0 |
| 2 | PB1 / T1 | Nút B2 (in "PB2"), R3, J4.2 | Nút giảm ngưỡng | Nhấn = 0 |
| 3 | PB2 / INT2 | Nút B3 (in "PB3"), R3, J4.3 | Bài ngắt ngoài INT2 | Nhấn = 0 |
| 4 | PB3 / OC0 | Nút B4 (in "PB4"), R3, J4.4 | Bài test Kit | Nhấn = 0 |
| 5 | PB4 / SS | R3, J4.5 | Để trống | |
| 6 | PB5 / MOSI | J2.1 (ISP), R3, J4.6 | Nạp chip | |
| 7 | PB6 / MISO | J2.9 (ISP), R3, J4.7 | Nạp chip | |
| 8 | PB7 / SCK | J2.7 (ISP), R3, J4.8 | Nạp chip | |
| 9 | RESET | R2 10 kΩ, C7 10 µF, nút Reset (in "PB5"), J2.5 | Reset | Tích cực mức thấp |
| 10 | VCC | +5 V, C4 100 nF | | |
| 11, 31 | GND | Mass | | |
| 12 | XTAL2 | XT1 8 MHz, C8 22 pF | Chưa dùng | Fuse đang chọn RC nội 1 MHz |
| 13 | XTAL1 | XT1 8 MHz, C9 22 pF | Chưa dùng | |
| 14 | PD0 / RXD | J8.3 qua R15 100 Ω, LED D3, J6.1 | UART nhận | |
| 15 | PD1 / TXD | J8.2 qua R14 100 Ω, LED D4, J6.2 | UART gửi | |
| 16 | PD2 / INT0 | LED D5, J6.3 | LED cảnh báo | Cần cắm JP1 |
| 17 | PD3 / INT1 | LED D6, J6.4 | LED cảnh báo | |
| 18 | PD4 / OC1B | LED D7, J6.5 | LED cảnh báo | |
| 19 | PD5 / OC1A | LCD RW (J7.5), LED D8, J6.6 | LCD RW = 0; bài Timer: OC1A | |
| 20 | PD6 / ICP | LCD RS (J7.4), LED D9, J6.7 | LCD RS | |
| 21 | PD7 / OC2 | LCD E (J7.6), LED D10, J6.8 | LCD E | |
| 22 | PC0 / SCL | LCD D0, thanh e qua R6, J5.1 | 7 thanh | |
| 23 | PC1 / SDA | LCD D1, thanh d qua R7, J5.2 | 7 thanh | |
| 24 | PC2 / TCK | LCD D2, thanh c qua R8, J5.3 | 7 thanh | Chân JTAG |
| 25 | PC3 / TMS | LCD D3, dấu chấm qua R9, J5.4 | 7 thanh | Chân JTAG |
| 26 | PC4 / TDO | LCD D4, thanh b qua R10, J5.5 | LCD D4, 7 thanh | Chân JTAG |
| 27 | PC5 / TDI | LCD D5, thanh a qua R11, J5.6 | LCD D5, 7 thanh | Chân JTAG |
| 28 | PC6 / TOSC1 | LCD D6, thanh f qua R12, J5.7 | LCD D6, 7 thanh | |
| 29 | PC7 / TOSC2 | LCD D7, thanh g qua R13, J5.8 | LCD D7, 7 thanh | |
| 30 | AVCC | Nối thẳng +5 V | Nguồn ADC | |
| 32 | AREF | C5 100 nF xuống GND | | Chọn tham chiếu AVCC trong ADMUX |
| 33–39 | PA7–PA1 | J3.8–J3.2 | **PA1 = LM35** | Không bật pull-up |
| 40 | PA0 / ADC0 | Con chạy VR1, C6 100 nF, J3.1 | Bài ADC biến trở | |

Các đầu cắm khác:

| Đầu cắm | Chân |
|---------|------|
| J2 – ISP | 1 MOSI, 2 VCC, 3 trống, 4 GND, 5 RESET, 6 GND, 7 SCK, 8 GND, 9 MISO, 10 GND |
| J7 – LCD1602 | 1 GND, 2 VCC, 3 V0 (qua R5 1 kΩ xuống GND), 4 RS = PD6, 5 RW = PD5, 6 E = PD7, 7–14 D0–D7 = PC0–PC7, 15–16 không nối |
| J8 – UART-USB | 1 trống, 2 FT_RX (từ TXD), 3 FT_TX (tới RXD), 4 VCC, 5 trống, 6 GND |
| J3–J6 | 8 chân của PORTA, PORTB, PORTC, PORTD theo thứ tự bit 0 → 7 |

## 2. Nhận xét khi phân tích sơ đồ

- **LED đơn và LED 7 thanh đều tích cực mức thấp.** Anode của 8 LED đơn nối chung qua điện trở băng R4 lên
  VCC (khi cắm JP1), cathode nối chân PORTD. LED 7 thanh là loại anode chung, chân chung nối VCC qua JP2.
  Vì vậy chân xuống 0 thì LED sáng; code mẫu của Viện ghi `PORTD = 0xFF` để tắt hết.
- **Nhãn nút trên bo lệch một số so với tên chân:** nút in "PB1" nối chân PB0, ..., nút in "PB5" là nút Reset.
  Trong tài liệu em gọi theo thứ tự B1–B4 cho khỏi nhầm.
- **Một chân phục vụ nhiều việc:** PORTC vừa là dữ liệu LCD vừa là LED 7 thanh; PD5–PD7 vừa là chân điều khiển
  LCD vừa là LED D8–D10. Hai jumper JP1, JP2 cho phép tắt LED khi dùng LCD.
- **PC2–PC5 trùng chân JTAG.** Chip mới có JTAG bật (HFUSE = 0x99) nên bốn chân này không dùng được làm I/O
  cho tới khi tắt JTAG (bằng fuse hoặc bằng phần mềm ghi bit JTD).
- **LCD nối đủ 8 bit nhưng có thể chạy 4 bit** bằng D4–D7 (PC4–PC7). Chân RW nối PD5 nên phải đặt PD5 = 0
  trong code (chỉ ghi). Tương phản cố định bằng R5 1 kΩ, đèn nền (chân 15, 16) không nối trên Kit.
- **PA0 đã có biến trở và tụ**, nên cảm biến LM35 phải cắm sang kênh khác; em chọn PA1 (ADC1).
- **UART có điện trở 100 Ω nối tiếp** (R14, R15) để hạn dòng khi cắm nhầm hoặc hai bên chưa cùng mức.

## 3. Fuse

| Fuse | Xuất xưởng | Ý nghĩa | Nếu muốn dùng thạch anh |
|------|-----------|---------|-------------------------|
| LFUSE | `0xE1` | CKSEL = 0001: RC nội 1 MHz | `0xFF`: thạch anh ngoài 8 MHz |
| HFUSE | `0x99` | JTAGEN = 0 (JTAG bật), SPIEN = 0 (cho nạp ISP) | `0xD9`: tắt JTAG |

Đồ án giữ nguyên fuse xuất xưởng (chạy 1 MHz) để tránh rủi ro ghi sai fuse làm "khóa" chip, và tắt JTAG bằng
phần mềm ở đầu mỗi chương trình. 1 MHz là đủ cho đo nhiệt độ, LCD và UART 9600 baud.

## 4. Danh mục linh kiện

Xem [bom.md](bom.md).
