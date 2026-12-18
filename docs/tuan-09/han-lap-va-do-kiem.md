# Tuần 9–10 (11/11 – 24/11/2026): Hàn lắp và đo kiểm bo Kit

PCB do Viện cấp, em hàn theo từng khối và đo ngay sau mỗi khối, chưa cắm chip vào đế cho tới khi nguồn đã
đúng. Làm như vậy nếu có lỗi thì biết ngay lỗi nằm ở khối vừa hàn.

## 1. Thứ tự hàn

| Bước | Khối | Linh kiện | Kiểm tra sau khi hàn |
|-----:|------|-----------|----------------------|
| 1 | Linh kiện thấp | Điện trở R1, R2, R5–R15, diode D1, điện trở băng R3, R4 (đúng chấm chân 1) | Nhìn mối hàn, đo giá trị điện trở trên bo |
| 2 | Nguồn | J1, C1, C2, C3, IC1 LM7805 + tản nhiệt, D2 + R1 | Chưa cắm chip: VCC – GND không chập; cấp 9 V đo VCC |
| 3 | Vi điều khiển | Đế DIP-40 (đúng chiều khuyết), C4, C5, XT1, C8, C9 | Thông mạch từ đế tới các đầu cắm |
| 4 | Reset | R2, C7 (đúng cực), nút Reset | RESET ~ 5 V, nhấn nút về 0 V |
| 5 | Nạp chip | J2 (khuyết hộp đúng chiều in trên bo) | Thông mạch J2 → chân 6, 7, 8, 9 của đế |
| 6 | Ngoại vi | 4 nút, VR1 + C6, LED D3–D10, LED 7 thanh, JP1, JP2 | LED đúng chiều (chân dài = anode) |
| 7 | Đầu cắm | J3–J8 | Thông mạch từng chân với đế |

Lưu ý: tụ hóa C1, C2, C7 và diode D1 có cực; LED dẹt và LED 7 thanh phải xoay đúng chiều; điện trở băng có
chấm ở chân chung (chân 1).

## 2. Đo nguồn trước khi cắm chip

Cấp 9 V từ adapter (hoặc nguồn có giới hạn dòng ~100 mA nếu mượn được):

| Điểm đo (que đen ở GND) | Mong đợi | Đo được |
|-------------------------|----------|---------|
| Điện trở VCC – GND (chưa cấp nguồn) | không chập (hàng kΩ trở lên) | |
| Sau D1 (chân IN của LM7805) | ~ 8,3 V (9 V − 0,7 V) | |
| VCC (chân OUT của LM7805) | 4,75–5,25 V | |
| Chân 10 (VCC) trên đế | = VCC | |
| Chân 30 (AVCC) trên đế | = VCC (lệch < 0,3 V) | |
| Chân 32 (AREF), chưa có chip | ~ 0 V | |
| Chân 9 (RESET), thả nút / nhấn nút | ~ 5 V / ~ 0 V | |
| Dòng tiêu thụ khi chưa cắm chip | vài mA (LED nguồn ~ 3 mA) | |

LED nguồn D2: dòng ≈ (5 − 2) V / 1 kΩ = 3 mA, đủ sáng.

## 3. Sau khi cắm chip

| Kiểm tra | Mong đợi | Kết quả |
|----------|----------|---------|
| VCC khi có chip, chưa nạp | 4,75–5,25 V | |
| Dòng tiêu thụ, LED tắt | ~ 18 mA (theo tài liệu của Viện) | |
| avrdude đọc chữ ký | `1E 94 03` | Lần đầu không đọc được, xem `docs/tuan-11` |

## 4. Lỗi phần cứng phát hiện

| STT | Hiện tượng | Nguyên nhân | Cách sửa | Trạng thái |
|----:|------------|-------------|----------|------------|
| 1 | Dãy LED đơn không sáng dù chân PORTD đã xuống 0 | Pad của JP1 bị bong, không thông sang chân chung của R4 | Hàn lại, nối thêm dây | Đã sửa |
| 2 | Đầu J8: chân VCC/GND đo ra 0 V dù LED nguồn sáng | Nghi mối hàn hoặc đường mạch tới J8 | Kiểm tra lại mối hàn J8, đi dây bổ sung nếu đứt | Chưa sửa |

Chi tiết quá trình nạp chip và các lỗi khác ở [`docs/tuan-11/nhat-ky-nap-chip.md`](../tuan-11/nhat-ky-nap-chip.md).
