/*
 * led7.h - LED 7 thanh anode chung D11 trên PORTC (cần cắm JP2)
 */
#ifndef LED7_H
#define LED7_H

#include <stdint.h>

/* Đặt PORTC làm đầu ra và tắt hết các thanh. */
void led7_khoitao(void);

/* Hiện chữ số so (0..9); cham = 1 thì sáng dấu chấm.
 * so >= 10 thì tắt hết các thanh (chỉ còn dấu chấm nếu cham = 1). */
void led7_hien(uint8_t so, uint8_t cham);

/* Trả về mẫu các thanh cần sáng của chữ số so (bit 1 = thanh sáng). */
uint8_t led7_ma(uint8_t so);

#endif
