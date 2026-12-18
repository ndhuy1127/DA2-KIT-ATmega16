/*
 * Bài 00 - Nạp thử chương trình đầu tiên cho Kit
 * Đúng đoạn mã ở mục 3.1, bước 4 trong tài liệu hướng dẫn của Viện.
 *
 * Kết quả mong đợi (cắm JP1 và JP2):
 *   - Dãy 8 LED đơn trên PORTD sáng xen kẽ: PORTD = 0xAA = 1010 1010, LED tích
 *     cực mức thấp nên D3, D5, D7, D9 (bit 0) sáng.
 *   - LED 7 thanh trên PORTC sáng toàn bộ "8.".
 *
 * Lần đầu nạp vào chip mới (fuse xuất xưởng HFUSE = 0x99, JTAG đang bật) chỉ
 * sáng được các thanh d, e, f, g: a, b, c, dot nằm trên PC5, PC4, PC2, PC3 là
 * 4 chân JTAG. Đây chính là lỗi đã gặp khi chạy thử bo (docs/tuan-11/nhat-ky-nap-chip.md).
 * Các bài từ 01 trở đi gọi jtag_tat() ở đầu main() để khắc phục.
 */
#include <avr/io.h>

int main(void)
{
    DDRD |= 0xFF;
    PORTD |= 0xAA;
    DDRC |= 0xFF;
    PORTC |= 0x00;

    for (;;) {
    }
}
