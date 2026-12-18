# Tuần 3 (30/09 – 06/10/2026): Vẽ lại sơ đồ nguyên lý Kit, gán footprint, chạy ERC

## 1. Kết quả

- Schematic KiCad: [`hardware/kicad/KIT-ATmega16.kicad_sch`](../../hardware/kicad/KIT-ATmega16.kicad_sch)
- Bản in PDF (A3): [`hardware/output/KIT-ATmega16-schematic.pdf`](../../hardware/output/KIT-ATmega16-schematic.pdf)
- Báo cáo ERC: [`hardware/kicad/erc.rpt`](../../hardware/kicad/erc.rpt)
- Netlist: [`hardware/kicad/KIT-ATmega16.net`](../../hardware/kicad/KIT-ATmega16.net)
- Danh sách linh kiện và cách nối dây (dữ liệu gốc): [`hardware/scripts/design.py`](../../hardware/scripts/design.py)

Sơ đồ vẽ lại theo "Hình 1 – Sơ đồ nguyên lý mạch Kit" trong tài liệu kỹ thuật của Viện. Ký hiệu linh kiện giữ
nguyên như Kit gốc (C1–C9, D1–D11, IC1, IC2, J1–J8, JP1, JP2, PB1–PB5, R1–R15, VR1, XT1, H1–H5) để đối chiếu
với bo thật được dễ. Toàn bộ mạch nằm trên một trang A3: khối nguồn ở góc dưới bên trái, cổng nạp J2 và
điện trở kéo lên R3 ở góc trên bên trái, nút nhấn ở giữa bên trái, vi điều khiển ở giữa, các đầu cắm cổng
J3–J6 bên phải chip, LED đơn, LED 7 thanh, LCD và UART ở mép phải. Các tín hiệu nối với nhau bằng nhãn.

## 2. Symbol và footprint

Tất cả lấy từ thư viện có sẵn của KiCad 10, không phải tự vẽ thêm:

| Linh kiện | Ký hiệu trên bo | Symbol | Footprint |
|-----------|-----------------|--------|-----------|
| ATmega16A-PU | IC2 | `MCU_Microchip_ATmega:ATmega16A-P` | `Package_DIP:DIP-40_W15.24mm_Socket` |
| LM7805 | IC1 | `Regulator_Linear:L7805` | `Package_TO_SOT_THT:TO-220-3_Vertical` |
| 1N4007 | D1 | `Diode:1N4007` | `Diode_THT:D_DO-41_SOD81_P10.16mm_Horizontal` |
| Giắc nguồn DC | J1 | `Connector:Barrel_Jack_Switch` | `Connector_BarrelJack:BarrelJack_Horizontal` |
| Tụ hóa 1000 µF | C1, C2 | `Device:C_Polarized` | `CP_Radial_D10.0mm_P5.00mm` |
| Tụ hóa 10 µF | C7 | `Device:C_Polarized` | `CP_Radial_D5.0mm_P2.00mm` |
| Tụ gốm | C3–C6, C8, C9 | `Device:C` | `C_Disc_D3.0mm_W1.6mm_P2.50mm` |
| Điện trở nằm | R2 | `Device:R` | `R_Axial_DIN0207_L6.3mm_D2.5mm_P7.62mm_Horizontal` |
| Điện trở dựng đứng | R1, R5–R15 | `Device:R` | `R_Axial_DIN0207_L6.3mm_D2.5mm_P2.54mm_Vertical` |
| Điện trở băng 9 chân | R3 (10 kΩ), R4 (1 kΩ) | `Device:R_Network08` | `Resistor_THT:R_Array_SIP9` |
| Thạch anh 8 MHz | XT1 | `Device:Crystal` | `Crystal:Crystal_HC49-4H_Vertical` |
| Biến trở 10 kΩ | VR1 | `Device:R_Potentiometer` | `Potentiometer_Bourns_3296W_Vertical` |
| LED nguồn Φ5 | D2 | `Device:LED` | `LED_THT:LED_D5.0mm` |
| LED dẹt | D3–D10 | `Device:LED` | `LED_THT:LED_Rectangular_W5.0mm_H2.0mm` |
| LED 7 thanh anode chung | D11 | `Display_Character:LTS-6960HR` | `Display_7Segment:7SegmentLED_LTS6760_LTS6780` |
| Nút nhấn 6 × 6 mm | PB1–PB5 | `Switch:SW_Push` | `Button_Switch_THT:SW_PUSH_6mm` |
| Đầu nạp ISP | J2 | `Conn_02x05_Odd_Even` | `Connector_IDC:IDC-Header_2x05_P2.54mm_Vertical` |
| Đầu cắm cổng PA–PD | J3–J6 | `Conn_01x08` | `PinHeader_1x08_P2.54mm_Vertical` |
| Đầu cắm LCD | J7 | `Conn_01x16` | `PinHeader_1x16_P2.54mm_Vertical` |
| Đầu cắm UART–USB | J8 | `Conn_01x06` | `PinSocket_1x06_P2.54mm_Vertical` |
| Jumper | JP1, JP2 | `Conn_01x02` | `PinHeader_1x02_P2.54mm_Vertical` |

Thư viện KiCad không có điện trở băng 9 chân đúng kiểu A09, nên dùng `R_Network08` (1 chân chung + 8 điện
trở), sơ đồ chân trùng với A09-103 / A09-102.

## 3. Đối chiếu với datasheet

| # | Hạng mục | Yêu cầu (datasheet, AN2519) | Trên Kit | Nhận xét |
|--:|----------|------------------------------|----------|----------|
| 1 | VCC, GND | VCC chân 10, GND chân 11 và 31, có tụ thoát 100 nF | C4 100 nF | Đạt |
| 2 | AVCC | Nối VCC, nên qua bộ lọc LC khi dùng ADC | AVCC (chân 30) nối thẳng VCC | Chấp nhận được với ADC 10 bit, lấy trung bình 16 mẫu để giảm nhiễu |
| 3 | AREF | Có tụ xuống GND khi chọn tham chiếu AVCC | C5 100 nF | Đạt |
| 4 | RESET | Có điện trở kéo lên, nút nhấn kéo xuống GND | R2 10 kΩ, C7 10 µF, nút PB5 | τ = R2·C7 = 0,1 s; mạch nạp kéo RESET xuống chủ động nên vẫn nạp ISP được |
| 5 | Thạch anh | Tụ 12–22 pF mỗi chân | XT1 8 MHz, C8 và C9 22 pF | Đạt; chỉ dùng khi fuse chọn thạch anh ngoài |
| 6 | ISP | MOSI = PB5, MISO = PB6, SCK = PB7, có RESET | J2: 1 MOSI, 5 RESET, 7 SCK, 9 MISO, 2 VCC, 4/6/8/10 GND | Đạt |
| 7 | LM7805 | Tụ vào từ 0,33 µF, tụ ra từ 0,1 µF | Vào C1 1000 µF; ra C2 1000 µF + C3 100 nF | Đạt |
| 8 | Chống ngược cực | Diode nối tiếp | D1 1N4007, sụt khoảng 0,7 V | Cần nguồn vào từ khoảng 7,7 V; tài liệu Viện ghi 9–12 V |
| 9 | Dòng LED đơn | Mỗi chân ≤ 20 mA (chìm dòng), tổng ≤ 100 mA mỗi cổng | (5 − 2) / 1 kΩ ≈ 3 mA, 8 LED ≈ 24 mA | Đạt |
| 10 | Nút nhấn | Có điện trở kéo lên, nhấn về GND | R3 10 kΩ kéo lên PB0–PB7 | Đạt |
| 11 | LCD | V0 qua điện trở/biến trở xuống GND | R5 1 kΩ cố định | Độ tương phản cố định; RW nối PD5 nên firmware phải giữ PD5 = 0 |
| 12 | UART | RXD nối TX của module, TXD nối RX, chung GND | PD0 ← R15 100 Ω ← FT_TX, PD1 → R14 100 Ω → FT_RX | Đạt |

## 4. Kiểm tra

- ERC trên KiCad 10.0.6: 0 lỗi, 0 cảnh báo (`erc.rpt`).
- So netlist KiCad với danh sách nối dây trong `design.py` bằng script `check_netlist.py`: 59 linh kiện,
  67 net, 221 chân, 0 sai lệch. Script kiểm tra cả ký hiệu, giá trị, footprint và tên net. Đã thử làm sai
  cố ý vài chỗ trong netlist để chắc chắn script phát hiện được lỗi.
- Các chân không dùng (chân 3 của J2; chân 1, 5 của J8; chân 15, 16 của J7) đều đánh dấu no-connect.

## 5. Những điểm cần nhớ khi lập trình (rút ra từ sơ đồ)

- LED đơn và LED 7 thanh đều tích cực mức thấp (ghi 0 thì sáng).
- PORTC dùng chung cho LED 7 thanh và LCD; PD5–PD7 dùng chung cho LED đơn và LCD: tháo JP1, JP2 khi chạy
  bài có LCD.
- PC2–PC5 trùng chân JTAG: với fuse xuất xưởng (JTAGEN bật) phải tắt JTAG bằng phần mềm thì mới dùng được.
- PD0, PD1 vừa là UART vừa nối LED D3, D4.
- Chân VCC/GND của J8 trên bo của em đo ra 0 V (xem `docs/tuan-09`), nên LM35 lấy nguồn ở J2.
