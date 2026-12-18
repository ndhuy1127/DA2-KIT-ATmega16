/*
 * lcd.h - LCD1602 (chip HD44780) chế độ 4 bit, chỉ ghi
 *
 * Nối trên Kit (J7): RS = PD6, RW = PD5, E = PD7, D4..D7 = PC4..PC7.
 * Chạy bài có LCD thì tháo JP2 (LED 7 thanh cũng nằm trên PORTC).
 */
#ifndef LCD_H
#define LCD_H

#include <stdint.h>

#define LCD_DO     0xDF   /* mã dấu độ trong bảng ký tự ROM A00 của HD44780 */

void lcd_khoitao(void);                         /* gọi sau jtag_tat() */
void lcd_gui(uint8_t b, uint8_t la_du_lieu);     /* 0 = lệnh, 1 = ký tự */
void lcd_lenh(uint8_t lenh);
void lcd_ky_tu(char c);
void lcd_chuoi(const char *s);
void lcd_xoa(void);
void lcd_vitri(uint8_t dong, uint8_t cot);       /* dong 0..1, cot 0..15 */

/* In số nguyên không dấu, đủ so_chu_so chữ số (thêm số 0 phía trước). */
void lcd_so(uint16_t gia_tri, uint8_t so_chu_so);

#endif
