# Phiếu báo cáo tuần

Nội dung từng tuần ở bên dưới; bản Word theo mẫu phiếu của bộ môn nằm cùng thư mục
(`772645_DA26111_Nguyễn-Đức-Huy_PhieuBaoCaoTuanN.docx`).

---

## Tuần 1 (16/09 – 22/09/2026) – Tiến độ tích lũy 10 %

**1. Công việc đã hoàn thành**
- Đọc yêu cầu đề tài và datasheet ATmega16/ATmega16A.
- Xác định các khối cần có của Kit: nguồn 5 V, xung nhịp và reset, nạp ISP, LED, nút nhấn, ADC, LCD1602, UART.
- Lập sơ đồ khối hệ thống và danh sách yêu cầu chức năng, đầu ra kiểm thử cho các giai đoạn sau.

**2. Minh chứng:** Datasheet ATmega16; tài liệu khảo sát và sơ đồ khối:
https://docs.google.com/document/d/12TGjtijgjJh1kBNQvoF12PvDoys2WtmYXmpb08b32zs/edit?usp=sharing;
`docs/tuan-01/yeu-cau-va-so-do-khoi.md`.

**3. Việc chưa hoàn thành:** Phân tích schematic tham khảo của thầy. Lý do là tuần này chưa lên phòng D8-705
báo cáo. Em sẽ tham khảo trước schematic của các anh chị và bạn bè khóa trước.

**4. Vướng mắc:** Hiện chưa có vướng mắc kỹ thuật.

**5. Kế hoạch tuần sau:**
- Lấy tài liệu Kit của Viện, phân tích chi tiết từng khối và lập bảng phân chân I/O.
- Lập BOM theo bảng linh kiện của Kit, chia ra phần mua, mượn, tận dụng.
- Rà soát nguồn, reset, xung nhịp, ISP theo datasheet; chuẩn bị vẽ lại schematic.

---

## Tuần 2 (23/09 – 29/09/2026) – Tiến độ tích lũy 20 %

**1. Công việc đã hoàn thành**
- Nhận tài liệu kỹ thuật Kit phát triển AVR của Viện (sơ đồ nguyên lý, mạch in, bảng linh kiện) ở phòng D8-705.
- Phân tích từng khối: nguồn LM7805, reset RC, thạch anh 8 MHz, ISP 10 chân, LED đơn và LED 7 thanh tích cực
  mức thấp, nút B1–B4, biến trở ADC0, LCD1602, UART-USB.
- Lập bảng phân chân đủ 40 chân; chốt cấu hình fuse (giữ xuất xưởng 0xE1/0x99, tắt JTAG bằng phần mềm).
- Lập BOM theo Bảng 1 của Viện, bổ sung LCD1602, module FT232RL, cảm biến LM35 cho phần ứng dụng.

**2. Minh chứng:** `docs/tuan-02/pinmap.md`, `docs/tuan-02/bom.md`.

**3. Việc chưa hoàn thành:** Không có.

**4. Vướng mắc:** PORTC dùng chung cho LCD và LED 7 thanh, PD5–PD7 dùng chung cho LCD và LED đơn; xử lý bằng
cách tháo jumper JP1, JP2 khi chạy bài có LCD. PC2–PC5 trùng chân JTAG.

**5. Kế hoạch tuần sau:** Vẽ lại schematic Kit trên KiCad, gán footprint, chạy ERC và đối chiếu với sơ đồ của Viện.

---

## Tuần 3 (30/09 – 06/10/2026) – Tiến độ tích lũy 30 %

**1. Công việc đã hoàn thành**
- Vẽ lại schematic Kit trên KiCad 10 đúng theo sơ đồ của Viện, giữ nguyên ký hiệu linh kiện (C1–C9, D1–D11,
  IC1, IC2, J1–J8, JP1, JP2, PB1–PB5, R1–R15, VR1, XT1).
- Gán footprint chân cắm cho tất cả linh kiện.
- Chạy ERC không còn lỗi; so netlist KiCad với bảng nối dây bằng script, không có chỗ sai.

**2. Minh chứng:** `hardware/output/KIT-ATmega16-schematic.pdf`, `hardware/kicad/erc.rpt`, `docs/tuan-03/schematic.md`.

**3. Việc chưa hoàn thành:** Không có.

**4. Vướng mắc:** Thư viện KiCad không có sẵn ký hiệu điện trở băng 9 chân đúng kiểu, dùng ký hiệu
R_Network08 (chân chung + 8 điện trở).

**5. Kế hoạch tuần sau:** Bố trí linh kiện, đi dây PCB 2 lớp, chạy DRC, xuất Gerber và ảnh 3D.

---

## Tuần 4 (07/10 – 13/10/2026) – Tiến độ tích lũy 40 %

**1. Công việc đã hoàn thành**
- Bố trí linh kiện theo bố cục bo của Viện (bo 110 × 95 mm): khối nguồn ở mép trên, nút nhấn ở mép trái,
  vi điều khiển giữa bo với các đầu cắm cổng xung quanh, LCD và LED 7 thanh bên phải, dãy LED đơn và đầu cắm
  UART ở mép dưới.
- Đi dây 2 lớp, đổ đồng GND hai mặt; chạy DRC không còn lỗi, không còn chân chưa nối, PCB khớp schematic.
- Xuất Gerber, file khoan, BOM, ảnh 3D và bản in từng lớp.

**2. Minh chứng:** `hardware/output/` (Gerber, ảnh 3D), `hardware/kicad/drc.rpt`, `docs/tuan-04/pcb.md`.

**3. Việc chưa hoàn thành:** Không có. PCB dùng để hàn là bo do Viện cấp, bản vẽ KiCad để hiểu thiết kế và
đưa vào báo cáo.

**4. Vướng mắc:** Không có.

**5. Kế hoạch tuần sau:** Cài công cụ lập trình, dựng mạch mô phỏng Proteus, viết bài cổng ra/vào số.

---

## Tuần 5 (14/10 – 20/10/2026) – Tiến độ tích lũy 50 %

**1. Công việc đã hoàn thành**
- Cài avr-gcc, avrdude; viết script build `build.ps1` cho Windows.
- Dựng mạch mô phỏng Proteus nối đúng theo Kit (LED PORTD, 7 thanh PORTC, nút PB0–PB3, LCD, UART).
- Viết thư viện dùng chung (`board.h`, LED 7 thanh, nút nhấn) và các bài 00 (nạp thử), 01 (LED đơn, LED 7
  thanh), 02 (đọc 4 nút) theo ví dụ 3.1–3.3 của tài liệu hướng dẫn.

**2. Minh chứng:** `firmware/common/`, `firmware/labs/00..02`, `docs/tuan-05/mo-phong.md`, `simulation/`.

**3. Việc chưa hoàn thành:** Chưa nhận được PCB và linh kiện nên chưa hàn bo; chuyển phần hàn xuống tuần 9–10,
làm firmware trên mô phỏng trước.

**4. Vướng mắc:** make trên Windows lỗi khi thư mục có dấu tiếng Việt, đã chuyển sang build bằng `build.ps1`.

**5. Kế hoạch tuần sau:** Bài ngắt ngoài INT2 và Timer1.

---

## Tuần 6 (21/10 – 27/10/2026) – Tiến độ tích lũy 55 %

**1. Công việc đã hoàn thành**
- Bài 03: ngắt ngoài INT2 (nút B3), đếm số lần nhấn, chống dội bằng cách xóa cờ INTF2 sau 50 ms.
- Bài 04: Timer1 chế độ CTC, OCR1A = 62 499, chia 8 → ngắt mỗi 0,5 s ở 1 MHz; chân OC1A tự đảo ra 1 Hz.
- Tính và ghi lại công thức chu kỳ Timer, thứ tự cấu hình INT2 theo datasheet.

**2. Minh chứng:** `firmware/labs/03_ext_interrupt`, `firmware/labs/04_timer`, `docs/tuan-06/ngat-timer.md`.

**3. Việc chưa hoàn thành:** Không có.

**4. Vướng mắc:** INT0, INT1 nằm trên PD2, PD3 đang nối LED đơn nên dùng INT2 (PB2) có sẵn nút B3.

**5. Kế hoạch tuần sau:** Bài ADC đọc biến trở hiển thị LCD và bài UART giao tiếp máy tính.

---

## Tuần 7 (28/10 – 03/11/2026) – Tiến độ tích lũy 60 %

**1. Công việc đã hoàn thành**
- Viết thư viện ADC (tham chiếu AVCC, chia 8 → 125 kHz) và LCD1602 chế độ 4 bit (PC4–PC7, RS/RW/E = PD6/PD5/PD7).
- Bài 05: đo điện áp biến trở VR1 (ADC0), hiển thị giá trị ADC và mV lên LCD.
- Viết thư viện UART 9600 8N1; bài 06: gửi họ tên, MSSV lên máy tính mỗi giây, LCD chạy chữ, echo ký tự nhận.

**2. Minh chứng:** `firmware/labs/05_adc_lcd`, `firmware/labs/06_uart`, `docs/tuan-07/adc-lcd-uart.md`.

**3. Việc chưa hoàn thành:** Không có.

**4. Vướng mắc:** Ở 1 MHz, chế độ UART thường sai 7 % so với 9600 baud; đã bật U2X (UBRR = 12, sai 0,16 %).

**5. Kế hoạch tuần sau:** Bài tổng hợp đo nhiệt độ LM35; nhận PCB, mua linh kiện, bắt đầu hàn.

---

## Tuần 8 (04/11 – 10/11/2026) – Tiến độ tích lũy 65 %

**1. Công việc đã hoàn thành**
- Bài 07 (bài tổng hợp): đo nhiệt độ LM35 ở PA1, lấy trung bình 16 mẫu, hiển thị LCD đến 0,1 °C, ngưỡng cảnh
  báo chỉnh bằng B1/B2 lưu EEPROM, LED cảnh báo có trễ 0,5 °C, gửi số liệu UART mỗi giây; nhịp đo 0,5 s bằng
  ngắt Timer1.
- Vẽ lưu đồ chương trình, tính toán độ phân giải và ví dụ số.
- Nhận PCB Kit của Viện, mua đủ linh kiện theo BOM.

**2. Minh chứng:** `firmware/labs/07_lm35_nhiet_do`, `docs/tuan-08/ung-dung-lm35.md`.

**3. Việc chưa hoàn thành:** Chưa hàn xong bo, chuyển sang tuần 9–10.

**4. Vướng mắc:** PA0 đã nối biến trở VR1 nên LM35 phải dùng kênh ADC1 (PA1) qua đầu cắm J3.

**5. Kế hoạch tuần sau:** Hàn bo theo từng khối, đo nguồn trước khi cắm chip.

---

## Tuần 9 (11/11 – 17/11/2026) – Tiến độ tích lũy 70 %

**1. Công việc đã hoàn thành**
- Hàn linh kiện thấp, khối nguồn; kiểm tra không chập VCC – GND, cấp 9 V đo VCC trước khi hàn tiếp.
- Hàn đế IC, thạch anh, mạch reset, đầu nạp J2; kiểm tra thông mạch từ J2 tới chân chip.

**2. Minh chứng:** Ảnh bo đang hàn; bảng đo trong `docs/tuan-09/han-lap-va-do-kiem.md`.

**3. Việc chưa hoàn thành:** Còn khối LED, nút, đầu cắm.

**4. Vướng mắc:** Không có.

**5. Kế hoạch tuần sau:** Hàn nốt các khối còn lại, kiểm tra ngoại quan và thông mạch toàn bo.

---

## Tuần 10 (18/11 – 24/11/2026) – Tiến độ tích lũy 75 %

**1. Công việc đã hoàn thành**
- Hàn xong LED đơn, LED 7 thanh, nút, biến trở, jumper và các đầu cắm J3–J8.
- Kiểm tra ngoại quan, thông mạch từng chân đế IC tới đầu cắm, không chập giữa các chân kề nhau.
- Viết bài 08 kiểm tra nhanh toàn bộ Kit (LED, 7 thanh, nút, biến trở, UART) để dùng khi nạp lần đầu.

**2. Minh chứng:** Ảnh bo hoàn chỉnh; `docs/tuan-09/han-lap-va-do-kiem.md`; `firmware/labs/08_test_kit`.

**3. Việc chưa hoàn thành:** Chưa nạp chip.

**4. Vướng mắc:** Em không có mạch nạp và oscilloscope riêng, phải mượn ở phòng thí nghiệm.

**5. Kế hoạch tuần sau:** Nạp chip qua USBasp, chạy lại các bài lab trên bo.

---

## Tuần 11 (25/11 – 01/12/2026) – Tiến độ tích lũy 78 %

**1. Công việc đã hoàn thành**
- Cài avrdude 8.2 và driver libusb cho USBasp; thử nạp chip lần đầu.
- Đo VCC, AVCC, RESET trên bo: đúng.

**2. Minh chứng:** `docs/tuan-11/nhat-ky-nap-chip.md` (sự cố 1).

**3. Việc chưa hoàn thành:** Chưa nạp được chip: avrdude báo `target does not answer` kể cả ở tốc độ rất chậm.

**4. Vướng mắc:** Chưa xác định được lỗi do bo hay do chip.

**5. Kế hoạch tuần sau:** Khoanh vùng: thử mạch nạp trên bo của bạn, đo thông mạch ISP, đổi chip.

---

## Tuần 12 (02/12 – 08/12/2026) – Tiến độ tích lũy 82 %

**1. Công việc đã hoàn thành**
- Cùng USBasp đọc được fuse trên bo của bạn → mạch nạp, cáp, driver tốt.
- Kiểm tra VCC, AVCC, RESET, thông mạch J2 → chip, chập chân kề: không có lỗi.
- Cắm một chip ATmega16 khác vào bo mình: đọc được ngay fuse 0xE1/0x99 → bo tốt, chip mua về bị lỗi.
- Thử cấp xung 500 kHz từ chip khác vào XTAL1 để cứu chip lỗi: không thành công.

**2. Minh chứng:** `docs/tuan-11/nhat-ky-nap-chip.md` (sự cố 1, 2).

**3. Việc chưa hoàn thành:** Chưa chạy được bài lab nào trên bo vì chưa có chip tốt đủ chân (chip mượn bị gãy
chân PA0, PA6).

**4. Vướng mắc / đề xuất:** Em mua chip mới ở cửa hàng linh kiện.

**5. Kế hoạch tuần sau:** Thay chip mới, nạp bài 00 và chạy lại các bài lab.

---

## Tuần 13 (09/12 – 15/12/2026) – Tiến độ tích lũy 90 %

**1. Công việc đã hoàn thành**
- Thay chip mới, đọc được ngay; nạp bài 00 ở tốc độ `-B 32` (chip chạy RC nội 1 MHz).
- Sửa lỗi dãy LED đơn không sáng do bong pad JP1.
- Phát hiện LED 7 thanh thiếu nét a, b, c, dot do JTAG đang bật (HFUSE 0x99); khắc phục bằng hàm tắt JTAG bằng
  phần mềm (ghi JTD hai lần).
- Ôn lại toàn bộ lý thuyết: thanh ghi, ADC, LCD, fuse, nạp chip để chuẩn bị bảo vệ.

**2. Minh chứng:** `docs/tuan-11/nhat-ky-nap-chip.md` (sự cố 3, 4); ảnh LED sáng trên bo.

**3. Việc chưa hoàn thành:** Đầu J8 đo ra 0 V ở chân VCC/GND, chưa sửa.

**4. Vướng mắc:** Không có.

**5. Kế hoạch tuần sau:** Chạy các bài 01–08 trên bo, đo nhiệt độ thực tế so với nhiệt kế, viết báo cáo.

---

## Tuần 14 (16/12 – 22/12/2026) – Tiến độ tích lũy 95 %

**1. Công việc đã hoàn thành**
- Rà soát và thống nhất toàn bộ tài liệu, mã nguồn theo đúng Kit của Viện (phân chân, fuse 1 MHz, LCD 4 bit).
- Viết báo cáo cuối kỳ theo bố cục của bộ môn: cơ sở lý thuyết, cấu hình Kit, các bài thực hành, ứng dụng LM35.

**2. Minh chứng:** Báo cáo `BaoCaoDoAn2_NguyenDucHuy.docx`; thư mục `docs/`, `firmware/`.

**3. Việc chưa hoàn thành:** Chạy bài 05–07 trên bo có gắn LCD và LM35, đo so sánh với nhiệt kế để điền bảng
số liệu; chụp ảnh, quay video demo; làm slide.

**4. Vướng mắc:** Không có.

**5. Kế hoạch tuần sau:** Hoàn thành phần đo thực tế và slide, sửa báo cáo theo góp ý của thầy, tập demo.
