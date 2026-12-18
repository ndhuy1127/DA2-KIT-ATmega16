# Danh mục vật tư (BOM) – Kit phát triển AVR và mạch đo nhiệt độ

Phần linh kiện trên bo lấy theo "Bảng 1 – Danh sách các linh kiện và mô-đun cần thiết cho mạch Kit" trong
tài liệu kỹ thuật của Viện. File BOM xuất từ KiCad ở [`hardware/output/bom.csv`](../../hardware/output/bom.csv).
Giá là giá tham khảo ở cửa hàng linh kiện Hà Nội tháng 9/2026. Tất cả linh kiện là loại chân cắm.

## 1. Linh kiện trên bo Kit

| STT | Ký hiệu | Linh kiện | Giá trị / model | SL | Đơn giá (đ) | Thành tiền (đ) |
|---:|---|---|---|---:|---:|---:|
| 1 | IC2 | Vi điều khiển | ATmega16A-PU, DIP-40 | 1 | 95.000 | 95.000 |
| 2 | (IC2) | Đế IC | DIP-40 | 1 | 3.000 | 3.000 |
| 3 | IC1 | IC ổn áp | LM7805, 5 V / 1 A, TO-220 | 1 | 5.000 | 5.000 |
| 4 | (IC1) | Tản nhiệt + ốc M3 | 15 × 10 × 21 mm | 1 bộ | 3.000 | 3.000 |
| 5 | C1, C2 | Tụ hóa | 1000 µF / 25 V, Φ10 mm | 2 | 3.000 | 6.000 |
| 6 | C3, C4, C5, C6 | Tụ gốm | 100 nF | 4 | 500 | 2.000 |
| 7 | C7 | Tụ hóa | 10 µF / 50 V | 1 | 500 | 500 |
| 8 | C8, C9 | Tụ gốm | 22 pF | 2 | 500 | 1.000 |
| 9 | D1 | Diode chỉnh lưu | 1N4007, 1 A / 1000 V | 1 | 500 | 500 |
| 10 | D2 | LED tròn | Φ5 mm, báo nguồn | 1 | 500 | 500 |
| 11 | D3–D10 | LED dẹt | 2 × 5 × 7 mm | 8 | 500 | 4.000 |
| 12 | D11 | LED 7 thanh | 0,56", 1 số, anode chung | 1 | 4.000 | 4.000 |
| 13 | XT1 | Thạch anh | 8 MHz, HC-49 | 1 | 3.000 | 3.000 |
| 14 | R1, R5–R13 | Điện trở | 1 kΩ, 1/4 W | 10 | 200 | 2.000 |
| 15 | R2 | Điện trở | 10 kΩ, 1/4 W | 1 | 200 | 200 |
| 16 | R14, R15 | Điện trở | 100 Ω, 1/4 W | 2 | 200 | 400 |
| 17 | R3 | Điện trở băng | 10 kΩ, 9 chân (A09-103) | 1 | 2.000 | 2.000 |
| 18 | R4 | Điện trở băng | 1 kΩ, 9 chân (A09-102) | 1 | 2.000 | 2.000 |
| 19 | VR1 | Biến trở vi chỉnh | 10 kΩ, 3296W | 1 | 4.000 | 4.000 |
| 20 | PB1–PB5 | Nút nhấn | 6 × 6 mm, 4 chân | 5 | 1.000 | 5.000 |
| 21 | J1 | Giắc nguồn DC | 5,5 × 2,1 mm | 1 | 3.000 | 3.000 |
| 22 | J2 | Giắc nạp ISP | IDC10 đực, 2,54 mm | 1 | 3.000 | 3.000 |
| 23 | J3–J6 | Đầu cắm mở rộng cổng | Header đực 1 × 8 | 4 | 1.000 | 4.000 |
| 24 | J7 | Đầu cắm LCD | Header đực 1 × 16 | 1 | 2.000 | 2.000 |
| 25 | J8 | Đầu cắm UART-USB | Header cái 1 × 6 | 1 | 1.500 | 1.500 |
| 26 | JP1, JP2 | Jumper | Header đực 1 × 2 + cầu nối | 2 | 500 | 1.000 |
| 27 | – | PCB Kit | Bo của Viện cấp | 1 | 0 | 0 |

## 2. Module ngoài, cảm biến và dụng cụ

| STT | Linh kiện / module | Thông số | SL | Nguồn | Đơn giá (đ) | Thành tiền (đ) |
|---:|---|---|---:|---|---:|---:|
| 28 | LCD1602 | 16 × 2, 5 V, chip HD44780 | 1 | Mua | 45.000 | 45.000 |
| 29 | Module UART-USB | FT232RL, mức 5 V | 1 | Mua | 60.000 | 60.000 |
| 30 | Cảm biến nhiệt độ | LM35DZ, TO-92 | 1 | Mua | 15.000 | 15.000 |
| 31 | Dây cắm | Đực – cái, 20 cm | 1 bó | Mua | 10.000 | 10.000 |
| 32 | Mạch nạp USBasp | ISP 10 chân | 1 | Đã có | 0 | 0 |
| 33 | Adapter | 9 V / 1 A, jack 5,5/2,1 mm | 1 | Tự có | 0 | 0 |
| 34 | ATmega16A-PU dự phòng | DIP-40 | 1 | Mua | 95.000 | 95.000 |

**Tổng dự kiến:** khoảng 157.600 đ linh kiện trên bo, 130.000 đ module và cảm biến, 95.000 đ chip dự phòng.

## 3. Mua, mượn hay tận dụng

- Đã có sẵn: USBasp, adapter 9 V.
- Mượn ở phòng D8-705 khi cần: nguồn DC có giới hạn dòng, đồng hồ vạn năng, oscilloscope, mỏ hàn, nhiệt kế.
- Mua mới: các linh kiện ở mục 1, LCD1602, module FT232RL, LM35 và một chip ATmega16A dự phòng.

## 4. Khác so với danh sách trong kế hoạch ban đầu

- Bỏ ma trận phím 4×4: Kit của Viện không có chỗ cắm bàn phím, phần nhập liệu dùng 4 nút B1–B4 có sẵn.
- Đổi module USB-UART sang loại FT232RL theo đúng đầu cắm J8 của Kit.
- Thêm LED 7 thanh, dãy LED dẹt, điện trở băng theo bảng linh kiện của Viện.
- Thêm cảm biến LM35 cho phần ứng dụng đo nhiệt độ.
- PCB do Viện cấp nên không phải đặt gia công.
- Mua thêm một chip dự phòng: thực tế con chip đầu tiên bị lỗi và phải thay (xem `docs/tuan-11`).
