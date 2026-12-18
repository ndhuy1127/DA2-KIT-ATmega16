/*
 * adc.h - Bộ ADC 10 bit của ATmega16A
 */
#ifndef ADC_H
#define ADC_H

#include <stdint.h>

/* Tham chiếu AVCC (5 V), kết quả căn phải, tần số ADC 50..200 kHz. */
void adc_khoitao(void);

/* Đo một lần kênh kenh (0..7 = PA0..PA7), trả về 0..1023. */
uint16_t adc_doc(uint8_t kenh);

/* Đo n lần (n <= 64) rồi trả về TỔNG, dùng để lấy trung bình. */
uint16_t adc_doc_tong(uint8_t kenh, uint8_t n);

/* Đổi giá trị ADC ra milivôn với Vref = 5000 mV. */
uint16_t adc_ra_mv(uint16_t adc);

#endif
