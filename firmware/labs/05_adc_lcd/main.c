/*
 * Bài 05 - Đo điện áp tương tự và hiển thị lên LCD
 * Theo ví dụ 3.4 trong tài liệu hướng dẫn của Viện.
 *
 * Yêu cầu:
 *   - ADC liên tục số hóa điện áp ở ADC0 (PA0, con chạy biến trở VR1).
 *   - LCD dòng 1: "Test ADC & LCD"
 *         dòng 2: "ADC0:0512 2500mV" (giá trị ADC 0..1023 và điện áp mV),
 *     cập nhật mỗi 200 ms.
 *
 * Phần cứng: cắm LCD vào J7, THÁO JP2 (LED 7 thanh dùng chung PORTC với LCD).
 * Xoay VR1 từ đầu này sang đầu kia: ADC chạy từ 0 đến 1023, điện áp 0..4995 mV.
 */
#include "board.h"
#include "adc.h"
#include "lcd.h"
#include <util/delay.h>

int main(void)
{
    jtag_tat();                 /* D4, D5 của LCD nằm trên PC4, PC5 (TDO, TDI) */

    DDRA = 0x00;                /* PORTA là đầu vào, không bật pull-up */
    PORTA = 0x00;

    adc_khoitao();
    lcd_khoitao();

    lcd_vitri(0, 0);
    lcd_chuoi("Test ADC & LCD");
    lcd_vitri(1, 0);
    lcd_chuoi("ADC0:");

    for (;;) {
        uint16_t adc = adc_doc(ADC_KENH_VR1);
        uint16_t mv = adc_ra_mv(adc);

        lcd_vitri(1, 5);
        lcd_so(adc, 4);
        lcd_ky_tu(' ');
        lcd_so(mv, 4);
        lcd_chuoi("mV");

        _delay_ms(200);
    }
}
