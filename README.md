# Kit phát triển AVR ATmega16 và mạch đo nhiệt độ LM35

Đồ án 2 – Học kỳ 20261 – Đại học Bách khoa Hà Nội

- **Mã lớp / mã đề tài:** 772645 / DA26111
- **Sinh viên thực hiện:** Nguyễn Đức Huy – 20233448
- **Giảng viên hướng dẫn:** ThS. Nguyễn Minh Đức

Đề tài gồm hai phần:

1. **Kit phát triển AVR của Viện Điện tử – Viễn thông:** phân tích và vẽ lại sơ đồ nguyên lý, mạch in trên
   KiCad; hàn lắp bo do Viện cấp; lập trình các bài thực hành cổng ra (8 LED đơn, LED 7 thanh), cổng vào
   (4 nút nhấn), ngắt ngoài, Timer, ADC + LCD1602, UART với máy tính.
2. **Ứng dụng:** mạch đo nhiệt độ dùng cảm biến LM35 nối vào PA1 (ADC1), hiển thị trên LCD, đặt ngưỡng bằng
   nút nhấn (lưu EEPROM), cảnh báo bằng LED khi vượt ngưỡng, gửi số liệu lên máy tính qua UART.

![Sơ đồ khối](docs/img/so-do-khoi.png)

![PCB 3D](hardware/output/KIT-ATmega16-3d-top.png)

## Tiến độ

| Tuần | Nội dung | Tài liệu | Trạng thái |
|------|----------|----------|------------|
| 1 | Tìm hiểu yêu cầu, datasheet, sơ đồ khối | [tuan-01](docs/tuan-01/yeu-cau-va-so-do-khoi.md) | Xong |
| 2 | Phân tích Kit của Viện, phân chân, BOM | [pinmap](docs/tuan-02/pinmap.md), [BOM](docs/tuan-02/bom.md) | Xong |
| 3 | Vẽ lại sơ đồ nguyên lý Kit, ERC | [tuan-03](docs/tuan-03/schematic.md), [PDF](hardware/output/KIT-ATmega16-schematic.pdf) | Xong |
| 4 | Vẽ mạch in, DRC, Gerber, ảnh 3D | [tuan-04](docs/tuan-04/pcb.md), [Gerber](hardware/output/KIT-ATmega16-gerber.zip) | Xong |
| 5 | Công cụ, mô phỏng, bài 00–02 (LED, LED 7 thanh, nút) | [tuan-05](docs/tuan-05/mo-phong.md) | Xong |
| 6 | Bài 03 ngắt INT2, bài 04 Timer1 | [tuan-06](docs/tuan-06/ngat-timer.md) | Xong |
| 7 | Bài 05 ADC + LCD, bài 06 UART | [tuan-07](docs/tuan-07/adc-lcd-uart.md) | Xong |
| 8 | Bài 07 đo nhiệt độ LM35 (bài tổng hợp) | [tuan-08](docs/tuan-08/ung-dung-lm35.md) | Xong |
| 9–10 | Hàn lắp bo, đo nguồn, thông mạch; bài 08 test Kit | [tuan-09](docs/tuan-09/han-lap-va-do-kiem.md) | Xong |
| 11–13 | Nạp chip, khoanh vùng lỗi chip, thay chip, sửa lỗi phần cứng | [nhật ký nạp chip](docs/tuan-11/nhat-ky-nap-chip.md) | Xong |
| 14 | Chạy các bài trên bo, đo LM35, báo cáo, slide | [phiếu tuần](docs/bao-cao-tuan/README.md) | Đang làm |
| 15 | Sửa báo cáo, tập demo, bảo vệ | | |

Lịch chi tiết và các thay đổi so với kế hoạch ban đầu: [ke-hoach-dieu-chinh.md](docs/ke-hoach/ke-hoach-dieu-chinh.md).

## Thư mục

```
docs/          kế hoạch, phiếu báo cáo tuần (bản Word), tài liệu từng tuần, báo cáo cuối kỳ
hardware/      project KiCad, file xuất (PDF, Gerber, BOM, ảnh 3D) và script hỗ trợ
firmware/      thư viện dùng chung (common/) và các bài lab 00–08
simulation/    hướng dẫn dựng mạch mô phỏng Proteus
```

## Build firmware

Trên Windows cài avr-gcc và avrdude bằng Scoop, sau đó:

```powershell
cd firmware
powershell -ExecutionPolicy Bypass -File build.ps1                         # build hết, ra build/*.hex
powershell -ExecutionPolicy Bypass -File build.ps1 -Lab 07_lm35_nhiet_do -Flash   # build và nạp 1 bài qua USBasp
```

Firmware mặc định build cho **1 MHz** vì chip giữ fuse xuất xưởng (LFUSE 0xE1, HFUSE 0x99: RC nội 1 MHz,
JTAG bật). JTAG được tắt bằng phần mềm trong mỗi chương trình (`jtag_tat()` trong `common/board.h`) nên không
cần ghi fuse. Ở 1 MHz, avrdude phải nạp chậm (`-B 32`, script đã thêm sẵn).

Nếu sau này ghi fuse để chạy thạch anh 8 MHz thì build với `-Fcpu 8000000`; chỉ ghi fuse khi đã đọc lại
đúng giá trị hiện tại và hiểu rõ từng bit.

## Phần cứng

Mở `hardware/kicad/KIT-ATmega16.kicad_pro` bằng KiCad 10. Schematic chạy ERC 0 lỗi; netlist khớp danh sách
nối dây (59 linh kiện, 67 net); PCB 110 × 95 mm chạy DRC 0 lỗi và khớp schematic. Chi tiết ở
[hardware/README.md](hardware/README.md).
