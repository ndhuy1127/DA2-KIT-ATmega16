# Phần cứng

Project KiCad 10 vẽ lại **Kit phát triển AVR (ATmega16) của Viện Điện tử – Viễn thông, ĐHBK Hà Nội**
theo tài liệu kỹ thuật của Viện (sơ đồ nguyên lý và mạch in). Ký hiệu, giá trị linh kiện và cách nối
giữ đúng như Kit gốc: nguồn DC 9–12 V qua LM7805, ATmega16 thạch anh 8 MHz, cổng nạp ISP 10 chân,
4 nút nhấn PB0–PB3 (trở kéo lên R3), nút Reset, biến trở VR1 vào ADC0, dãy 8 LED trên PORTD (JP1),
LED 7 thanh anode chung trên PORTC (JP2), header LCD 1602 (RS/RW/E = PD6/PD5/PD7, D0–D7 = PORTC),
header UART cho module FT232RL và 4 header cổng PA–PD.

- Bo mạch: **110 × 95 mm**, 2 lớp, toàn bộ linh kiện xuyên lỗ, đổ đồng GND cả hai mặt.
- `kicad/` – project KiCad (`KIT-ATmega16.kicad_pro`), báo cáo ERC, DRC và netlist.
- `output/` – schematic PDF, file Gerber nén, BOM, ảnh 3D và bản in từng lớp.
- `scripts/` – các script Python hỗ trợ:
  - `design.py`: danh sách linh kiện, footprint và cách nối dây (nguồn dữ liệu duy nhất).
  - `gen_schematic.py`: tạo file schematic từ `design.py`.
  - `check_netlist.py`: so netlist KiCad với `design.py` (net, tên net, linh kiện, giá trị, footprint).
  - `gen_pcb.py`: đặt linh kiện lên PCB theo bố trí của Kit gốc, trao đổi với Freerouting để đi dây, đổ đồng GND.

## Chạy lại các bước

Cần KiCad 10 và Python 3. Riêng bước đi dây cần thêm Java 25 và `freerouting-2.5.0.jar`.

```bash
export KICAD_BIN="/c/Users/<user>/AppData/Local/Programs/KiCad/10.0/bin"
sh hardware/build_sch.sh      # tạo schematic, chạy ERC, xuất netlist, kiểm tra, xuất PDF

export JAVA="<java 25>/bin/java.exe"
export FREEROUTING="<đường dẫn>/freerouting-2.5.0.jar"
sh hardware/build_pcb.sh      # đặt linh kiện, đi dây, đổ đồng, chạy DRC, xuất Gerber, BOM, ảnh 3D
```

Lưu ý: `build_pcb.sh` đặt và đi dây lại từ đầu, nên sẽ ghi đè những gì đã chỉnh tay trên PCB. Khi đã sửa
layout trong KiCad thì chỉ chạy riêng các lệnh `kicad-cli pcb drc` và `export`.

Khác biệt nhỏ so với Kit gốc: thạch anh XT1 và các tụ C3, C4, C5, C8, C9 đặt cạnh đế IC2 thay vì bên trong
lòng đế (để vùng courtyard không chồng nhau khi chạy DRC).
