# Tuần 8 (04/11 – 10/11/2026): Bài tổng hợp – mạch đo nhiệt độ dùng LM35

Mã nguồn: [`firmware/labs/07_lm35_nhiet_do/main.c`](../../firmware/labs/07_lm35_nhiet_do/main.c)

## 1. Yêu cầu

- Đo nhiệt độ môi trường bằng LM35, hiển thị lên LCD 16×2 đến 0,1 °C, cập nhật mỗi 0,5 s.
- Ngưỡng cảnh báo chỉnh bằng nút (B1 tăng, B2 giảm 1 °C), nhớ trong EEPROM khi mất điện.
- Vượt ngưỡng thì LCD hiện "CAO!" và 3 LED D5–D7 sáng.
- Mỗi giây gửi một dòng số liệu lên máy tính qua UART để ghi lại.

Bài này ghép tất cả các phần đã làm: GPIO, nút chống dội, Timer + ngắt, ADC, LCD, UART, thêm EEPROM.

## 2. Cảm biến LM35

LM35 là IC cảm biến nhiệt độ **tương tự** của Texas Instruments: điện áp ra tỉ lệ tuyến tính 10 mV/°C theo
thang Celsius (0 °C ra 0 V), đã hiệu chuẩn sẵn khi sản xuất. Nguồn 4–30 V, dòng tiêu thụ dưới 60 µA nên gần
như không tự nóng. Sai số điển hình ±0,5 °C ở 25 °C (bản LM35DZ ±0,6 °C, dải 0–100 °C). Mạch cơ bản (không có
điện trở xuống nguồn âm) đo được từ khoảng 2 °C trở lên.

Vỏ TO-92 có 3 chân: +Vs, Vout, GND. Nối vào Kit:

| LM35 | Kit |
|------|-----|
| +Vs | 5 V – chân 2 của đầu ISP J2 (lúc chạy không cắm mạch nạp nên đầu này rảnh) |
| Vout | PA1 – J3 chân 2 |
| GND | GND – chân 4 (hoặc 6, 8, 10) của J2 |

Trên bo của em, chân VCC/GND ở đầu J8 đo ra 0 V dù LED nguồn sáng (chưa sửa), nên không lấy nguồn ở J8.

Không cắm vào PA0 vì PA0 đã nối con chạy biến trở VR1 và tụ C6. Dây nên ngắn, nếu dài thì thêm tụ 100 nF
giữa +Vs và GND sát cảm biến.

## 3. Tính toán

Với tham chiếu AVCC = 5 V, ADC 10 bit:

$$\text{ADC} = \frac{V_\text{in} \times 1024}{5000\ \text{mV}}, \qquad
\text{bước lượng tử} = \frac{5000}{1024} = 4{,}88\ \text{mV} \approx 0{,}49\ ^\circ\text{C}$$

Vì 10 mV ứng với 1 °C nên **số milivôn chính là nhiệt độ × 10**. Chương trình đo 16 lần, lấy tổng rồi tính
nhiệt độ theo đơn vị 0,1 °C chỉ bằng số nguyên:

$$t_{10} = \frac{\text{tổng} \times 5000}{1024 \times 16}$$

Tổng lớn nhất 16 × 1023 = 16 368 vẫn vừa 16 bit, nhưng tích `tổng × 5000` phải tính bằng 32 bit.

Ví dụ phòng 28 °C: V = 280 mV → mỗi lần đo ADC ≈ 57,3 (nhảy giữa 57 và 58) → tổng ≈ 917 →
t10 = 917 × 5000 / 16384 = 279 → hiển thị **27.9 °C**.

Lấy trung bình giúp số đo đỡ nhảy và hiển thị được giá trị nằm giữa hai bước lượng tử, nhưng độ phân giải
của một lần đo vẫn là 0,49 °C; nên trong báo cáo ghi "hiển thị đến 0,1 °C, độ phân giải ADC 0,49 °C".

## 4. Lưu đồ chương trình

```mermaid
flowchart TD
    A([Bật nguồn / Reset]) --> B[Tắt JTAG bằng JTD]
    B --> C[Khởi tạo: PA1 vào, LED cảnh báo ra,<br/>nút, ADC, UART, LCD, Timer1 0,5 s]
    C --> D[Đọc ngưỡng từ EEPROM<br/>nếu > 99 thì lấy 30 °C]
    D --> E[In khung LCD, bật ngắt sei]
    E --> F{Nút vừa nhấn?}
    F -- B1 / B2 --> G[Tăng / giảm ngưỡng<br/>ghi EEPROM, cập nhật LCD]
    G --> H
    F -- không --> H{Cờ 0,5 s<br/>từ ngắt Timer1?}
    H -- chưa --> F
    H -- rồi --> I[Đo ADC kênh 1 16 lần<br/>t10 = tổng x 5000 / 16384]
    I --> J{So với ngưỡng<br/>có trễ 0,5 °C}
    J --> K[Bật / tắt LED D5–D7<br/>in nhiệt độ và trạng thái lên LCD]
    K --> L{Đủ 1 s?}
    L -- rồi --> M[Gửi UART: T=27.9C N=30C OK]
    M --> F
    L -- chưa --> F
```

Trễ (hysteresis) 0,5 °C: bật cảnh báo khi t > ngưỡng, chỉ tắt khi t < ngưỡng − 0,5 °C, để LED không chớp tắt
liên tục khi nhiệt độ dao động quanh ngưỡng.

Màn hình LCD:

```
Nhiet do: 27.9°C
Nguong:30°C  OK
```

Dấu độ là ký tự mã 0xDF trong bảng ký tự của HD44780.

## 5. Lưu ý phần cứng

- Tháo JP2 (LED 7 thanh dùng chung PORTC với LCD). Cắm JP1 nếu muốn thấy LED cảnh báo; khi đó LED D8–D10 sẽ
  nháy theo tín hiệu LCD và D3–D4 nháy theo UART, không ảnh hưởng hoạt động.
- PD5 là chân RW của LCD nên Timer1 ở bài này không được bật đầu ra OC1A (khác bài 04).
- Ngưỡng nằm trong EEPROM; file `.hex` không chứa vùng EEPROM nên lần chạy đầu ngưỡng là 30 °C.

## 6. Kế hoạch đo kiểm trên bo thật

Đặt LM35 cạnh một nhiệt kế chuẩn, ghi đồng thời số trên LCD và nhiệt kế:

| Lần | Điều kiện | LCD (°C) | Nhiệt kế (°C) | Sai lệch (°C) |
|----:|-----------|---------:|--------------:|--------------:|
| 1 | Trong phòng | | | |
| 2 | Trong phòng | | | |
| 3 | Trong phòng | | | |
| 4 | Cầm cảm biến trong tay | | | |
| 5 | Gần cốc nước nóng | | | |

Thử thêm: chỉnh ngưỡng thấp hơn nhiệt độ phòng → LED sáng, LCD hiện "CAO!"; tắt nguồn bật lại → ngưỡng vẫn giữ.
