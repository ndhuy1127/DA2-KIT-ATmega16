/*
 * lcd.c - Điều khiển LCD1602 ở chế độ 4 bit
 *
 * Mỗi byte gửi thành 2 lần 4 bit: nửa cao trước, nửa thấp sau, mỗi lần kèm
 * một xung E (LCD chốt dữ liệu ở sườn xuống của E). RW luôn = 0 (chỉ ghi),
 * nên không đọc cờ bận mà chờ đủ thời gian theo datasheet HD44780:
 *   lệnh thường ~37 µs, lệnh xóa màn hình / về đầu ~1,52 ms.
 */
#include "board.h"
#include "lcd.h"
#include <util/delay.h>

/* Đưa 4 bit cao của b ra PC4..PC7, giữ nguyên PC0..PC3, rồi tạo xung E. */
static void lcd_nibble(uint8_t b)
{
    LCD_DATA_PORT = (LCD_DATA_PORT & 0x0F) | (b & 0xF0);
    LCD_CTRL_PORT |= (1 << LCD_E);
    _delay_us(1);                         /* E rộng tối thiểu 450 ns */
    LCD_CTRL_PORT &= (uint8_t)~(1 << LCD_E);
    _delay_us(1);
}

void lcd_gui(uint8_t b, uint8_t la_du_lieu)
{
    if (la_du_lieu)
        LCD_CTRL_PORT |= (1 << LCD_RS);   /* RS = 1: ký tự */
    else
        LCD_CTRL_PORT &= (uint8_t)~(1 << LCD_RS);   /* RS = 0: lệnh */
    lcd_nibble(b);                        /* 4 bit cao */
    lcd_nibble((uint8_t)(b << 4));        /* 4 bit thấp */
    _delay_us(50);
}

void lcd_lenh(uint8_t lenh)
{
    lcd_gui(lenh, 0);
    if (lenh <= 0x03)                     /* 0x01 xóa, 0x02 về đầu: chậm */
        _delay_ms(2);
}

void lcd_ky_tu(char c)
{
    lcd_gui((uint8_t)c, 1);
}

void lcd_chuoi(const char *s)
{
    while (*s)
        lcd_ky_tu(*s++);
}

void lcd_xoa(void)
{
    lcd_lenh(0x01);
}

void lcd_vitri(uint8_t dong, uint8_t cot)
{
    /* DDRAM: dòng 1 bắt đầu ở 0x00, dòng 2 ở 0x40; lệnh đặt địa chỉ = 0x80 | địa chỉ */
    lcd_lenh((uint8_t)(0x80 | (dong ? 0x40 : 0x00) | (cot & 0x0F)));
}

void lcd_so(uint16_t gia_tri, uint8_t so_chu_so)
{
    char buf[5];
    for (int8_t i = 4; i >= 0; i--) {     /* tách chữ số từ hàng đơn vị lên */
        buf[i] = (char)('0' + gia_tri % 10);
        gia_tri /= 10;
    }
    if (so_chu_so > 5)
        so_chu_so = 5;
    for (uint8_t i = 5 - so_chu_so; i < 5; i++)
        lcd_ky_tu(buf[i]);
}

void lcd_khoitao(void)
{
    /* PD5 (RW), PD6 (RS), PD7 (E) và PC4..PC7 là đầu ra */
    LCD_CTRL_DDR |= (1 << LCD_RS) | (1 << LCD_RW) | (1 << LCD_E);
    LCD_CTRL_PORT &= (uint8_t)~((1 << LCD_RS) | (1 << LCD_RW) | (1 << LCD_E));
    LCD_DATA_DDR |= 0xF0;

    _delay_ms(50);                        /* chờ LCD tự khởi động (> 40 ms) */

    /* Chuỗi đồng bộ theo datasheet: gửi nửa byte 0x3 ba lần rồi 0x2 */
    lcd_nibble(0x30);
    _delay_ms(5);
    lcd_nibble(0x30);
    _delay_us(150);
    lcd_nibble(0x30);
    _delay_us(150);
    lcd_nibble(0x20);                     /* từ đây LCD hiểu là 4 bit */
    _delay_us(150);

    lcd_lenh(0x28);                       /* 4 bit, 2 dòng, ký tự 5x8 */
    lcd_lenh(0x08);                       /* tắt hiển thị */
    lcd_lenh(0x01);                       /* xóa màn hình */
    lcd_lenh(0x06);                       /* viết xong con trỏ sang phải */
    lcd_lenh(0x0C);                       /* bật hiển thị, ẩn con trỏ */
}
