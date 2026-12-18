# Kế hoạch thực hiện (bản điều chỉnh)

Kế hoạch ban đầu (`KeHoachDA2.docx`, lập ngày 16/09/2026) có 10 tuần và dự kiến hàn bo ở tuần 5. Sau khi nhận
tài liệu Kit của Viện ở tuần 2, đề tài được thống nhất theo đúng Kit này và bổ sung phần ứng dụng đo nhiệt độ
LM35. Từ tuần 5, phần firmware làm trước trên mô phỏng Proteus; phần hàn bo chuyển xuống tuần 9–10. Lần nạp
chip đầu tiên gặp lỗi chip nên phần chạy trên bo kéo dài thêm tuần 11–14.

| Tuần | Thời gian | Nội dung | Sản phẩm | Trạng thái |
|------|-----------|----------|----------|------------|
| 1 | 16/09 – 22/09 | Đọc yêu cầu, datasheet, lập sơ đồ khối | `docs/tuan-01` | Xong |
| 2 | 23/09 – 29/09 | Phân tích Kit của Viện, phân chân, BOM | `docs/tuan-02` | Xong |
| 3 | 30/09 – 06/10 | Vẽ lại schematic Kit trên KiCad, ERC | Schematic, `erc.rpt` | Xong |
| 4 | 07/10 – 13/10 | Vẽ PCB 2 lớp, DRC, Gerber, ảnh 3D | PCB, `drc.rpt`, Gerber | Xong |
| 5 | 14/10 – 20/10 | Công cụ, mô phỏng Proteus, bài 00–02 (LED, 7 thanh, nút) | `firmware/labs/00..02` | Xong |
| 6 | 21/10 – 27/10 | Bài 03 ngắt INT2, bài 04 Timer1 | `labs/03`, `labs/04` | Xong |
| 7 | 28/10 – 03/11 | Bài 05 ADC + LCD, bài 06 UART | `labs/05`, `labs/06` | Xong |
| 8 | 04/11 – 10/11 | Bài 07 đo nhiệt độ LM35 (bài tổng hợp); nhận PCB, mua linh kiện | `labs/07`, `docs/tuan-08` | Xong |
| 9 | 11/11 – 17/11 | Hàn khối nguồn, MCU, reset, ISP; đo nguồn | Bảng đo VCC/AVCC/RESET | Xong |
| 10 | 18/11 – 24/11 | Hàn ngoại vi, đầu cắm; kiểm tra thông mạch; bài 08 test Kit | Bo hoàn chỉnh, `labs/08` | Xong |
| 11 | 25/11 – 01/12 | Nạp chip lần đầu | Nhật ký nạp chip | Lỗi: chip không trả lời |
| 12 | 02/12 – 08/12 | Khoanh vùng lỗi, kết luận chip hỏng, thử cứu chip | `docs/tuan-11` | Xong |
| 13 | 09/12 – 15/12 | Thay chip, nạp được; sửa pad JP1, tắt JTAG bằng phần mềm | Bo chạy bài 00 | Xong |
| 14 | 16/12 – 22/12 | Chạy bài 01–08 trên bo, đo LM35 so với nhiệt kế, báo cáo, slide | Báo cáo, slide, video | Đang làm |
| 15 | 23/12 – 29/12 | Sửa báo cáo theo góp ý, tập demo, bảo vệ | Bản cuối | |

## Thay đổi so với kế hoạch ban đầu

| Mục | Ban đầu | Điều chỉnh | Lý do |
|-----|---------|-----------|-------|
| Thiết kế bo | Vẽ lại schematic mẫu | Vẽ lại đúng Kit của Viện trên KiCad | Bo dùng để hàn là bo Viện cấp |
| Ma trận phím 4×4 (FR8) | Quét bàn phím 4×4 | 4 nút B1–B4 có chống dội | Kit không có chỗ cắm bàn phím |
| Bài tổng hợp (FR9) | Theo yêu cầu GVHD | Mạch đo nhiệt độ LM35 + LCD + cảnh báo + UART | Đề bài ứng dụng của học phần |
| Xung nhịp | Thạch anh 8 MHz (fuse 0xFF/0xD9) | Giữ RC nội 1 MHz (fuse 0xE1/0x99), tắt JTAG bằng phần mềm | Tránh rủi ro ghi sai fuse; 1 MHz đủ dùng |
| Hàn bo | Tuần 5 | Tuần 9–10 | Chờ PCB, làm firmware trên mô phỏng trước |
| Đo kiểm trên bo | Tuần 9 | Tuần 11–14 | Chip đầu tiên bị lỗi, phải khoanh vùng và thay chip |
