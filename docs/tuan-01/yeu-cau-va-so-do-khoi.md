# Tuần 1 (16/09 – 22/09/2026): Tìm hiểu yêu cầu và lập sơ đồ khối

## 1. Đề tài làm những gì

Đồ án 2 gồm hai phần, giống cách các khóa trước đã làm với Kit phát triển AVR của Viện Điện tử – Viễn thông:

1. **Kit phát triển ATmega16.** Tìm hiểu sơ đồ Kit của Viện, vẽ lại schematic và mạch in trên KiCad,
   hàn lắp bo, đo kiểm, rồi viết chương trình thử từng ngoại vi: cổng ra (LED đơn, LED 7 thanh), cổng vào
   (nút nhấn), ngắt ngoài, Timer, ADC, LCD1602, UART.
2. **Ứng dụng: mạch đo nhiệt độ dùng LM35.** Dùng Kit đã làm để đo nhiệt độ môi trường bằng cảm biến
   tương tự LM35, hiển thị lên LCD 16×2, có cảnh báo vượt ngưỡng và gửi số liệu lên máy tính.

Mục tiêu chung:

- Hiểu và vẽ lại được Kit dựa trên sơ đồ tham khảo của Viện và datasheet ATmega16A.
- Làm trọn quy trình: schematic, PCB, hàn lắp, kiểm tra nguồn – reset – xung nhịp – nạp chip.
- Có chương trình thử riêng cho từng ngoại vi và một bài tổng hợp (đo nhiệt độ).
- Ghi lại số liệu đo, lỗi gặp phải và cách sửa để đưa vào báo cáo.

## 2. Yêu cầu chức năng

| Mã | Yêu cầu | Kiểm tra bằng cách |
|----|---------|--------------------|
| FR1 | Bo lên nguồn đúng 5 V, không chập, ATmega16 nạp được chương trình qua ISP | Đo VCC, AVCC; avrdude đọc đúng chữ ký `1E 94 03` |
| FR2 | GPIO điều khiển được LED đơn, LED 7 thanh và đọc được 4 nút nhấn | Bài `01_gpio_led`, `02_button` |
| FR3 | Ngắt ngoài bắt đúng sự kiện nhấn nút | Bài `03_ext_interrupt` (INT2 – nút B3) |
| FR4 | Timer tạo được nhịp thời gian chính xác | Bài `04_timer`: ngắt 0,5 s, OC1A ra 1 Hz |
| FR5 | ADC đọc được điện áp biến trở, giá trị hợp lý | Bài `05_adc_lcd`, so với đồng hồ vạn năng |
| FR6 | UART gửi, nhận được với máy tính ở 9600 8N1 | Bài `06_uart`, log trên terminal |
| FR7 | LCD1602 hiển thị được chữ và số | Bài `05_adc_lcd`, `06_uart` |
| FR8 | Nút nhấn có chống dội, mỗi lần nhấn chỉ tính một lần | Bài `03_ext_interrupt`, `07_lm35_nhiet_do` |
| FR9 | Ghép các ngoại vi thành bài đo nhiệt độ LM35 | Bài `07_lm35_nhiet_do`: LCD, nút, LED cảnh báo, UART |
| FR10 | Bước nào cũng có mã nguồn và minh chứng (ảnh, video, log, bảng đo) | Thư mục `firmware/`, `docs/` |

Yêu cầu riêng của phần ứng dụng:

- Đo nhiệt độ môi trường trong khoảng 2–100 °C, hiển thị đến 0,1 °C, cập nhật mỗi 0,5 s.
- Ngưỡng cảnh báo chỉnh được bằng nút, nhớ được khi mất điện.
- Gửi số liệu lên máy tính mỗi giây để ghi lại và so sánh với nhiệt kế chuẩn.

## 3. Sơ đồ khối

```mermaid
flowchart LR
    DC["Adapter 9–12 V<br/>jack J1"] --> PROT["D1 1N4007<br/>chống ngược cực"] --> REG["LM7805 + C1, C2, C3<br/>ổn áp 5 V"]
    REG -- "+5V (VCC, AVCC)" --> MCU
    CLK["Thạch anh 8 MHz<br/>C8, C9 22 pF"] --> MCU
    RST["Reset: R2 10 kΩ, C7 10 µF<br/>nút Reset"] --> MCU
    ISP["J2 ISP 10 chân<br/>(USBasp)"] <--> MCU
    MCU["ATmega16A<br/>DIP-40"]
    MCU -- PORTD --> LED["8 LED đơn D3–D10<br/>(JP1)"]
    MCU -- PORTC --> SEG["LED 7 thanh D11<br/>(JP2)"]
    BTN["Nút B1–B4"] -- "PB0–PB3" --> MCU
    POT["Biến trở VR1"] -- "PA0 / ADC0" --> MCU
    LM35["Cảm biến LM35"] -- "PA1 / ADC1" --> MCU
    MCU -- "PD5–PD7, PC4–PC7" --> LCD["LCD1602 (J7)<br/>chế độ 4 bit"]
    MCU <-- "PD0 RXD / PD1 TXD" --> UART["Module FT232RL (J8)"] <--> PC["Máy tính"]
    MCU <--> HDR["Đầu cắm J3–J6<br/>PORTA..PORTD"]
```

## 4. Các khối chính của Kit

- **Nguồn:** adapter 9–12 V vào jack J1, qua diode 1N4007 để không hỏng mạch khi cắm ngược cực, vào LM7805
  lấy ra 5 V. Tụ hóa 1000 µF ở hai đầu LM7805 và tụ 100 nF ở đầu ra để lọc. LED D2 báo có nguồn.
- **Vi điều khiển:** ATmega16A vỏ DIP-40 cắm trên đế để thay được. Tụ C4 100 nF gần chân VCC. AVCC nối thẳng
  VCC, AREF có tụ C5 100 nF xuống GND.
- **Xung nhịp:** thạch anh 8 MHz với hai tụ 22 pF. Chip mới xuất xưởng chạy RC nội 1 MHz; muốn dùng thạch
  anh phải ghi fuse.
- **Reset:** R2 10 kΩ kéo lên, C7 10 µF xuống GND tạo trễ khi bật nguồn, nút Reset kéo RESET xuống 0.
- **Nạp chip:** đầu cắm ISP 10 chân chuẩn USBasp (MOSI, MISO, SCK, RESET, VCC, GND).
- **Ngoại vi có sẵn:** 8 LED đơn trên PORTD, LED 7 thanh trên PORTC (hai jumper JP1, JP2 để bật/tắt), 4 nút
  trên PB0–PB3, biến trở VR1 trên PA0, chỗ cắm LCD1602 và module UART–USB, 4 đầu cắm mở rộng.
- **Thêm cho ứng dụng:** cảm biến LM35 cắm vào PA1 qua đầu cắm J3, lấy nguồn 5 V và GND của Kit.

## 5. Tài liệu tham khảo

- Viện Điện tử – Viễn thông, *Tài liệu kỹ thuật mô tả thiết kế của mạch Kit phát triển cho vi điều khiển AVR*
  (sơ đồ nguyên lý, mạch in, danh sách linh kiện).
- Viện Điện tử – Viễn thông, *Tài liệu hướng dẫn xây dựng một số ứng dụng cơ bản với vi điều khiển AVR*
  (các ví dụ cổng ra số, cổng vào số, ADC – LCD, UART).
- Microchip, *ATmega16A Data Sheet*: sơ đồ chân, thanh ghi ngoại vi, fuse, đặc tính điện.
- Microchip, *AN2519 – AVR Microcontroller Hardware Design Considerations*: nguồn, reset, xung nhịp, ISP.
- Texas Instruments, *LM35 Precision Centigrade Temperature Sensors*.
- Hitachi, *HD44780U (LCD-II) Dot Matrix Liquid Crystal Display Controller/Driver*.
- Datasheet LM7805, 1N4007; tài liệu KiCad, avr-gcc, avr-libc, avrdude.

Bản khảo sát tài liệu đầy đủ: https://docs.google.com/document/d/12TGjtijgjJh1kBNQvoF12PvDoys2WtmYXmpb08b32zs/edit?usp=sharing
