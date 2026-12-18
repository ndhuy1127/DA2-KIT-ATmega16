# Tuần 4 (07/10 – 13/10/2026): Vẽ mạch in 2 lớp, chạy DRC, xuất Gerber

![PCB 3D mặt trên](../../hardware/output/KIT-ATmega16-3d-top.png)

## 1. Kết quả

- File PCB: [`hardware/kicad/KIT-ATmega16.kicad_pcb`](../../hardware/kicad/KIT-ATmega16.kicad_pcb)
- Báo cáo DRC: [`hardware/kicad/drc.rpt`](../../hardware/kicad/drc.rpt)
- Gerber và file khoan: [`hardware/output/KIT-ATmega16-gerber.zip`](../../hardware/output/KIT-ATmega16-gerber.zip)
  (F_Cu, B_Cu, F_Mask, B_Mask, F_Silkscreen, B_Silkscreen, Edge_Cuts, PTH/NPTH drill, job file)
- Ảnh 3D mặt trên, mặt dưới, góc nghiêng: `hardware/output/KIT-ATmega16-3d-*.png`
- Bản in từng lớp tỉ lệ 1:1: `hardware/output/KIT-ATmega16-*.pdf`
- BOM xuất từ KiCad: [`hardware/output/bom.csv`](../../hardware/output/bom.csv)

PCB dùng để hàn là bo do Viện cấp. Bản vẽ KiCad dùng để hiểu thiết kế, đối chiếu khi đo kiểm và đưa vào báo cáo.

## 2. Thông số bo

| Thông số | Giá trị |
|----------|---------|
| Kích thước | 110 × 95 mm, 2 lớp |
| Linh kiện | Toàn bộ chân cắm (THT), dễ hàn tay |
| Lỗ bắt vít | H1–H4 ở bốn góc, H5 cho tản nhiệt LM7805, M3 |
| Độ rộng đường mạch | Tín hiệu 0,4 mm; nguồn (+5V, VIN, GND) 0,8 mm |
| Khoảng cách tối thiểu | 0,3 mm giữa các đường, 0,3 mm tới mép bo |
| Via | 1,0/0,5 mm (tín hiệu), 1,2/0,6 mm (nguồn); tổng 12 via |
| Đi dây | 576 đoạn dây, đi tự động bằng Freerouting rồi kiểm tra lại trên KiCad |
| Đổ đồng | GND cả hai mặt, pad nối vào vùng đồng qua thermal relief |

Các thông số này nằm trong khả năng của các xưởng làm mạch phổ thông.

## 3. Cách bố trí

Bố trí bám theo ảnh mặt Top của bo Viện, để khi cầm bo thật đối chiếu được ngay:

- **Mép trên:** giắc nguồn J1, diode D1, tụ C1, LM7805 (IC1, lỗ tản nhiệt H5 phía sau), tụ C2, LED nguồn
  D2 + R1, biến trở VR1 + C6.
- **Mép trái:** 4 nút B1–B4 (PB1–PB4), bên dưới là R2, nút Reset (PB5) và C7.
- **Giữa bo:** đế DIP-40 của IC2; bên trái là đầu nạp J2, đầu cắm J4 (PB), R3, J6 (PD); bên phải là J3 (PA)
  và J5 (PC).
- **Bên phải:** đầu cắm LCD J7, LED 7 thanh D11 với R10–R13 phía trên và R6–R9 phía dưới, jumper JP2.
- **Mép dưới:** dãy LED D3–D10, điện trở băng R4, jumper JP1, đầu cắm UART J8 với R14, R15, và R5.

Khác bo gốc một điểm: thạch anh XT1 và các tụ C3, C4, C5, C8, C9 đặt cạnh đế IC2 thay vì nằm trong lòng đế
như bo của Viện, vì đặt bên trong thì vùng courtyard chồng lên đế DIP-40 và DRC báo lỗi.

## 4. Kiểm tra

- DRC trên KiCad 10.0.6 có bật kiểm tra khớp schematic (`--schematic-parity`): 0 lỗi, 0 chân chưa nối,
  0 chỗ lệch với schematic, không còn cảnh báo silkscreen.
- Đã dời chữ ký hiệu ở những chỗ linh kiện sát nhau cho dễ đọc; chữ trên lớp silkscreen:
  "KIT AVR ATmega16 / SET – HUST / Nguyen Duc Huy – 20233448".

## 5. Chạy lại

Xem [`hardware/README.md`](../../hardware/README.md): `build_sch.sh` tạo schematic và chạy ERC,
`build_pcb.sh` đặt linh kiện, đi dây, đổ đồng, chạy DRC và xuất toàn bộ file.
