/*
 * adc.c - Đọc ADC kiểu hỏi vòng (polling)
 *
 * ADMUX : REFS1:0 = 01 -> Vref = AVCC (chân 30 nối thẳng VCC 5 V trên Kit),
 *         ADLAR = 0 -> kết quả căn phải, MUX4:0 = số kênh.
 * ADCSRA: ADEN bật ADC, ADSC ra lệnh đo, ADPS2:0 chọn hệ số chia.
 * Datasheet yêu cầu tần số xung ADC 50..200 kHz để đủ 10 bit:
 *   F_CPU = 1 MHz -> chia 8   = 125 kHz
 *   F_CPU = 8 MHz -> chia 64  = 125 kHz
 * Một lần đo mất 13 chu kỳ ADC = 104 µs.
 */
#include "board.h"
#include "adc.h"

void adc_khoitao(void)
{
    ADMUX = (1 << REFS0);                                  /* AVCC, kênh 0 */
#if F_CPU <= 1600000UL
    ADCSRA = (1 << ADEN) | (1 << ADPS1) | (1 << ADPS0);   /* chia 8 */
#else
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1);   /* chia 64 */
#endif
    adc_doc(0);    /* lần đo đầu sau khi bật ADC mất 25 chu kỳ, đo bỏ một lần */
}

uint16_t adc_doc(uint8_t kenh)
{
    ADMUX = (ADMUX & 0xE0) | (kenh & 0x07);   /* giữ REFS, ADLAR; chỉ đổi MUX */
    ADCSRA |= (1 << ADSC);                    /* bắt đầu đo */
    while (ADCSRA & (1 << ADSC))              /* phần cứng xóa ADSC khi đo xong */
        ;
    return ADCW;                              /* đọc ADCL rồi ADCH */
}

uint16_t adc_doc_tong(uint8_t kenh, uint8_t n)
{
    uint16_t tong = 0;                        /* 64 x 1023 = 65472 vẫn vừa 16 bit */
    for (uint8_t i = 0; i < n; i++)
        tong += adc_doc(kenh);
    return tong;
}

uint16_t adc_ra_mv(uint16_t adc)
{
    /* Phải ép sang 32 bit: 1023 * 5000 = 5 115 000, tràn kiểu 16 bit. */
    return (uint16_t)((uint32_t)adc * 5000UL / 1024UL);
}
