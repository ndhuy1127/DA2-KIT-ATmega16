# Tuần 11–13 (25/11 – 15/12/2026): Nạp chip lần đầu và sửa lỗi

Nhật ký ghi lại các lần thử nạp chip trên bo đã hàn, cách khoanh vùng lỗi và kết quả.

Công cụ: mạch nạp USBasp, cáp 10 chân, avrdude 8.2 (cài bằng scoop), driver libusb; đồng hồ vạn năng.

## Sự cố 1 – Mạch nạp không bắt tay được với chip

**Hiện tượng:** avrdude báo `target does not answer` / `initialization failed, rc=-1`, kể cả khi hạ tốc độ
SCK xuống rất chậm (`-B 100`).

**Khoanh vùng từng bước:**

| Bước | Kiểm tra | Kết quả |
|-----:|----------|---------|
| 1 | Cắm cùng USBasp, cùng cáp, cùng máy vào bo Kit của bạn (cùng thiết kế) | Đọc được fuse `0xE1 / 0x99` → máy tính, driver, USBasp, cáp đều tốt |
| 2 | Đo VCC (chân 10), AVCC (chân 30) trên bo mình | Có đủ 5 V |
| 3 | Đo RESET (chân 9) | Mức cao, nhấn nút thì về 0 → mạch reset tốt |
| 4 | Thông mạch J2 → chip: 1 → 6 (MOSI), 9 → 7 (MISO), 7 → 8 (SCK), 5 → 9 (RESET), GND, VCC | Thông đủ |
| 5 | Chập giữa các chân kề nhau ở đế IC và J2 | Không chập |
| 6 | Thay dây, xoay lại cáp, so chiều đầu cắm với bo của bạn | Giống nhau, vẫn lỗi |
| 7 | Thử cấp nguồn 5 V và 3,3 V | Vẫn lỗi |
| 8 | Cắm một con ATmega16 khác (bị gãy chân 34 – PA6 và chân 40 – PA0, không liên quan ISP) vào bo mình | **Đọc được ngay** fuse `0xE1 / 0x99` |

**Kết luận:** bo không lỗi; con chip ATmega16A mua trên mạng (quảng cáo "NEW Original") có vấn đề – có thể
là chip đã bị đặt fuse dùng xung nhịp ngoài, bị tắt SPIEN, hoặc chip hỏng/hàng làm lại.

## Sự cố 2 – Thử cứu chip bằng cách cấp xung nhịp ngoài

**Giả thuyết:** chip bị đặt CKSEL sang xung ngoài, không có xung thì không trả lời mạch nạp.

**Cách làm:** cho con chip gãy chân chạy chương trình phát xung: Timer1 chế độ CTC, `OCR1A = 0`, không chia,
đảo chân OC1A (PD5, chân 19) mỗi lần khớp → f = F_CPU / (2 · 1 · (1 + 0)) = 500 kHz. Nối chân 19 của chip này
vào XTAL1 (chân 13) của chip lỗi, chung GND. Đồng hồ vạn năng đo chân 19 được khoảng 2 V (giá trị trung bình
của xung vuông), xác nhận có xung.

**Kết quả:** đọc 6 lần ở SCK 16 kHz và 8 kHz đều thất bại. Kết luận chip hỏng hẳn hoặc đã tắt SPIEN (khi đó
chỉ nạp lại được bằng mạch nạp điện áp cao). Không thử thêm, chuyển sang thay chip.

## Sự cố 3 – Dãy LED đơn không sáng

Thay chip mới, đọc được ngay (fuse `0xE1 / 0x99`). Nạp bài `00_kit_test` (`PORTD = 0xAA`, `PORTC = 0x00`)
ở tốc độ `-B 32` (tốc độ mặc định 93 kHz bị lỗi vì chip chạy RC nội 1 MHz, SCK phải nhỏ hơn F_CPU/4).

Dãy LED đơn tắt hết. Đo: hai chân JP1 đều có 5 V nhưng không thông sang chân chung của R4 → **pad JP1 bị bong**.
Hàn lại → 4 LED D3, D5, D7, D9 sáng xen kẽ đúng như tính toán (0xAA = 1010 1010, bit 0 thì sáng).

## Sự cố 4 – LED 7 thanh thiếu nét

`PORTC = 0x00` lẽ ra sáng đủ "8.", nhưng chỉ sáng d, e, f, g. Ba thanh a, b, c và dấu chấm nằm trên PC5, PC4,
PC2, PC3 – đúng 4 chân JTAG (TDI, TDO, TCK, TMS). Nguyên nhân: fuse xuất xưởng `HFUSE = 0x99` có JTAGEN = 0,
tức JTAG đang bật và chiếm 4 chân này.

**Khắc phục:** tắt JTAG bằng phần mềm – ghi bit JTD trong thanh ghi MCUCSR hai lần liên tiếp trong vòng 4 chu
kỳ máy (hàm `jtag_tat()` trong `board.h`, gọi đầu tiên trong `main()`). Không phải ghi lại fuse nên không có
rủi ro khóa chip. Kiểm tra mã máy sau khi biên dịch: hai lệnh `out 0x34, r24` liền nhau, thỏa điều kiện 4 chu
kỳ.

## Bảng tổng hợp

| STT | Sự cố | Nguyên nhân | Cách xử lý | Thời gian |
|----:|-------|-------------|------------|-----------|
| 1 | USBasp không bắt tay | Chip mua về bị lỗi | Khoanh vùng, thay chip | 03/12 – 10/12 |
| 2 | Cứu chip bằng xung ngoài thất bại | Chip hỏng hoặc tắt SPIEN | Bỏ chip | 04/12 |
| 3 | LED đơn không sáng | Bong pad JP1 | Hàn lại | 10/12 |
| 4 | 7 thanh thiếu a, b, c, dot | JTAG bật (HFUSE 0x99) | Ghi JTD bằng phần mềm | 10/12 |
| 5 | Nạp ở tốc độ mặc định lỗi | Chip chạy 1 MHz | Nạp với `-B 32` | 10/12 |

## Bài học

- Khoanh vùng bằng cách thay từng thành phần một (mạch nạp, bo, chip) nhanh hơn đo mò.
- Mua chip ở nơi tin cậy và luôn có chip dự phòng; dùng đế IC để thay chip dễ.
- Đọc kỹ fuse mặc định: JTAG bật sẵn ảnh hưởng trực tiếp tới PORTC trên Kit này.
- Lần đầu nạp chip mới nên để tốc độ chậm (`-B 32`) vì chip đang chạy 1 MHz.
