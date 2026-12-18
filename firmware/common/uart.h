/*
 * uart.h - USART của ATmega16A, khung 8N1, nối module FT232RL qua J8
 */
#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart_khoitao(void);              /* 9600 baud (UART_BAUD), 8N1, bật cả TX và RX */
void uart_gui(char c);
void uart_chuoi(const char *s);
void uart_so(uint16_t gia_tri);       /* in số không dấu, không thêm số 0 phía trước */
void uart_xuong_dong(void);           /* "\r\n" */
uint8_t uart_co_du_lieu(void);        /* 1 nếu đã nhận được byte chưa đọc */
char uart_nhan(void);                 /* chờ và trả về byte nhận được */

#endif
