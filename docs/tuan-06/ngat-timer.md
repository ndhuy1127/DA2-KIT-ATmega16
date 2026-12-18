# Tuần 6 (21/10 – 27/10/2026): Ngắt ngoài và Timer/Counter

## 1. Bài 03 – Ngắt ngoài INT2

Mã nguồn: [`firmware/labs/03_ext_interrupt/main.c`](../../firmware/labs/03_ext_interrupt/main.c)

ATmega16A có ba ngắt ngoài: INT0 (PD2), INT1 (PD3), INT2 (PB2). Trên Kit, PD2 và PD3 đang nối LED đơn, còn
PB2 nối nút B3 có sẵn điện trở kéo lên, nên em dùng **INT2**.

Cấu hình:

| Thanh ghi | Bit | Giá trị | Ý nghĩa |
|-----------|-----|---------|---------|
| `MCUCSR` | ISC2 | 0 | INT2 kích bằng sườn xuống (lúc nhấn nút) |
| `GICR` | INT2 | 1 | Cho phép ngắt INT2 |
| `GIFR` | INTF2 | ghi 1 | Xóa cờ ngắt đang treo |
| `SREG` | I | 1 (`sei()`) | Bật ngắt toàn cục |

Datasheet lưu ý: đổi ISC2 có thể tự sinh ra một ngắt, nên thứ tự đúng là tắt INT2 → đổi ISC2 → xóa INTF2 →
bật lại INT2. INT2 chỉ bắt được sườn (không có kiểu mức thấp như INT0, INT1) và chạy được cả khi không có
xung nhịp I/O.

Hoạt động: mỗi lần nhấn B3, hàm phục vụ ngắt `ISR(INT2_vect)` chỉ bật cờ `co_ngat`; vòng lặp chính thấy cờ
thì tăng số đếm, hiện hàng đơn vị lên LED 7 thanh và cả số đếm dạng nhị phân lên dãy LED đơn. Nút B1 xóa số
đếm, đọc bằng cách hỏi vòng để so sánh hai cách.

**Chống dội:** tiếp điểm nảy vài ms sinh ra nhiều sườn xuống. Sau khi xử lý một lần nhấn, chương trình chờ
nhả nút, chờ thêm 50 ms rồi ghi 1 vào INTF2 để bỏ các ngắt sinh ra do nảy. Biến `co_ngat` khai báo
`volatile` vì nó bị thay đổi trong ISR.

## 2. Bài 04 – Timer1 chế độ CTC

Mã nguồn: [`firmware/labs/04_timer/main.c`](../../firmware/labs/04_timer/main.c)

Ở chế độ CTC (Clear Timer on Compare Match), Timer1 đếm từ 0 tới `OCR1A` rồi tự về 0. Chu kỳ một lần khớp:

$$T = \frac{N\,(1 + \text{OCR1A})}{F_\text{CPU}}$$

Muốn T = 0,5 s với F_CPU = 1 MHz, chọn hệ số chia N = 8:

$$\text{OCR1A} = \frac{1\,000\,000}{8} \times 0{,}5 - 1 = 62\,499 \;(< 65\,535)$$

Nếu chạy 8 MHz thì chọn N = 64, OCR1A vẫn bằng 62 499.

| Thanh ghi | Giá trị | Ý nghĩa |
|-----------|---------|---------|
| `TCCR1A` | `COM1A0 = 1` | Đảo chân OC1A (PD5) mỗi lần khớp |
| `TCCR1B` | `WGM12 = 1`, `CS11 = 1` | CTC với TOP = OCR1A, chia 8 |
| `OCR1A` | 62 499 | 0,5 s |
| `TIMSK` | `OCIE1A = 1` | Ngắt khi khớp |

Kết quả:

- Chân OC1A (PD5) đảo mỗi 0,5 s do phần cứng, không cần lệnh nào trong vòng lặp → LED D8 nhấp nháy với chu kỳ
  1 s (1 Hz). Đo được tại đầu cắm J6 chân 6.
- Ngắt `TIMER1_COMPA` đếm số nửa giây; LED 7 thanh hiện hàng đơn vị của số giây, dấu chấm đảo mỗi 0,5 s, các LED
  đơn hiện số giây dạng nhị phân.

So với `_delay_ms`: hàm trễ bắt CPU chạy vòng lặp rỗng, còn Timer chạy song song, CPU rảnh để làm việc khác.
Bài đo nhiệt độ (tuần 8) dùng đúng cách này để tạo nhịp đo 0,5 s.

## 3. Kết quả mô phỏng

| Bài | Mong đợi | Kết quả |
|-----|----------|---------|
| 03_ext_interrupt | Mỗi lần nhấn B3 tăng đúng 1, B1 xóa về 0 | |
| 04_timer | OC1A (PD5) ra sóng vuông 1 Hz; 7 thanh đếm giây | Tần số đo: ____ Hz |
