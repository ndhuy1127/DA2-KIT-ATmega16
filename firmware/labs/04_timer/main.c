/*
 * Bài 04 - Timer/Counter1 chế độ CTC và ngắt so sánh
 *
 * Timer1 đếm từ 0 lên OCR1A rồi tự về 0 (CTC, WGM13:0 = 0100). Mỗi lần khớp:
 *   - phần cứng tự đảo chân OC1A (PD5) vì COM1A1:0 = 01 -> LED D8 nhấp nháy;
 *   - sinh ngắt TIMER1_COMPA -> chương trình đếm giây.
 *
 * Chu kỳ ngắt T = N * (1 + OCR1A) / F_CPU. Muốn T = 0,5 s:
 *   F_CPU = 1 MHz, N = 8  : OCR1A = 1 000 000 / 8 * 0,5 - 1  = 62 499
 *   F_CPU = 8 MHz, N = 64 : OCR1A = 8 000 000 / 64 * 0,5 - 1 = 62 499
 * (62 499 < 65 535 nên vừa thanh ghi 16 bit.)
 * Chân OC1A đảo mỗi 0,5 s -> sóng vuông chu kỳ 1 s (1 Hz), đo được ở J6 chân 6.
 *
 * Hiển thị: LED 7 thanh hiện hàng đơn vị của số giây, dấu chấm đảo mỗi 0,5 s;
 * các LED đơn còn lại hiện số giây dạng nhị phân.
 * Phần cứng: cắm JP1 và JP2.
 */
#include "board.h"
#include "led7.h"
#include <avr/interrupt.h>

#if F_CPU == 1000000UL
#define T1_CHIA   (1 << CS11)                  /* N = 8 */
#define T1_OCR    62499
#elif F_CPU == 8000000UL
#define T1_CHIA   ((1 << CS11) | (1 << CS10))  /* N = 64 */
#define T1_OCR    62499
#else
#error "Chỉ tính sẵn cho F_CPU = 1 MHz hoặc 8 MHz"
#endif

static volatile uint8_t nua_giay = 0;           /* số lần ngắt chưa xử lý */

ISR(TIMER1_COMPA_vect)
{
    nua_giay++;
}

static void timer1_khoitao(void)
{
    DDRD |= (1 << PD5);                         /* OC1A phải là đầu ra */
    TCCR1A = (1 << COM1A0);                     /* đảo OC1A khi khớp */
    OCR1A = T1_OCR;
    TCNT1 = 0;
    TIMSK |= (1 << OCIE1A);                     /* cho phép ngắt so sánh A */
    TCCR1B = (1 << WGM12) | T1_CHIA;            /* CTC, chọn hệ số chia -> timer chạy */
}

int main(void)
{
    jtag_tat();

    LED_PORT = 0xFF;
    LED_DDR = 0xFF;
    led7_khoitao();
    timer1_khoitao();
    sei();

    uint8_t giay = 0;
    uint8_t cham = 0;
    led7_hien(0, 0);

    for (;;) {
        if (nua_giay) {
            cli();                              /* đọc - sửa biến dùng chung với ISR */
            nua_giay--;
            sei();

            cham ^= 1;
            if (!cham)                          /* đủ 2 lần 0,5 s = 1 s */
                giay++;

            led7_hien(giay % 10, cham);
            LED_PORT = (uint8_t)~giay;          /* bit PD5 do OC1A điều khiển, ghi vào không ảnh hưởng */
        }
    }
}
