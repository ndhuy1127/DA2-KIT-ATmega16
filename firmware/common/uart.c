/*
 * uart.c - Truyền nhận nối tiếp kiểu hỏi vòng
 *
 * Tính UBRR:
 *   chế độ thường : UBRR = F_CPU / (16 * baud) - 1
 *   bật U2X       : UBRR = F_CPU / (8 * baud) - 1
 * Ở 1 MHz, 9600 baud:
 *   thường -> 5,51 -> 6 -> baud thật 8929, sai 7 %  (quá lớn, nhận ký tự rác)
 *   U2X    -> 12,02 -> 12 -> baud thật 9615, sai 0,16 %  => chọn U2X
 * Ở 8 MHz, U2X: UBRR = 103 -> 9615 baud, cũng sai 0,16 %.
 */
#include "board.h"
#include "uart.h"

#define UBRR_GIATRI ((F_CPU + 4UL * UART_BAUD) / (8UL * UART_BAUD) - 1)   /* làm tròn */

void uart_khoitao(void)
{
    UCSRA = (1 << U2X);                            /* tốc độ gấp đôi */
    UBRRH = (uint8_t)(UBRR_GIATRI >> 8);
    UBRRL = (uint8_t)UBRR_GIATRI;
    UCSRB = (1 << RXEN) | (1 << TXEN);             /* bật nhận, bật truyền */
    /* UCSRC dùng chung địa chỉ với UBRRH: phải ghi kèm URSEL = 1.
     * UCSZ1:0 = 11 -> 8 bit dữ liệu; UPM = 00 không chẵn lẻ; USBS = 0 -> 1 stop. */
    UCSRC = (1 << URSEL) | (1 << UCSZ1) | (1 << UCSZ0);
}

void uart_gui(char c)
{
    while (!(UCSRA & (1 << UDRE)))   /* chờ thanh ghi dữ liệu trống */
        ;
    UDR = (uint8_t)c;
}

void uart_chuoi(const char *s)
{
    while (*s)
        uart_gui(*s++);
}

void uart_so(uint16_t gia_tri)
{
    char buf[6];
    uint8_t n = 0;
    do {
        buf[n++] = (char)('0' + gia_tri % 10);
        gia_tri /= 10;
    } while (gia_tri);
    while (n)
        uart_gui(buf[--n]);
}

void uart_xuong_dong(void)
{
    uart_gui('\r');
    uart_gui('\n');
}

uint8_t uart_co_du_lieu(void)
{
    return (UCSRA & (1 << RXC)) ? 1 : 0;
}

char uart_nhan(void)
{
    while (!uart_co_du_lieu())
        ;
    return (char)UDR;
}
