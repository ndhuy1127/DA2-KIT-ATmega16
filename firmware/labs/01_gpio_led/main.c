/*
 * Bài 01 - Điều khiển cổng ra số (LED đơn và LED 7 thanh)
 * Theo ví dụ 3.2 trong tài liệu hướng dẫn của Viện.
 *
 * Yêu cầu:
 *   - LED đơn: bật nguồn thì tắt hết; cứ 0,5 s sáng thêm một LED (từ trái sang
 *     phải) thành dải sáng dài dần; đủ 8 LED thì tắt hết và lặp lại.
 *   - LED 7 thanh: bật nguồn hiện 0; cứ 0,5 s tăng 1 và đảo dấu chấm; quá 9
 *     thì quay về 0.
 *
 * Phần cứng: cắm JP1 (LED đơn) và JP2 (LED 7 thanh), không cắm LCD.
 * LED đơn trên PORTD sáng khi chân ở mức 0, nên "dải sáng" là các bit 0.
 */
#include "board.h"
#include "led7.h"
#include <util/delay.h>

int main(void)
{
    jtag_tat();                 /* lấy lại PC2..PC5 cho các thanh a, b, c, dot */

    LED_PORT = 0xFF;            /* tắt hết LED đơn trước khi đặt đầu ra */
    LED_DDR = 0xFF;
    led7_khoitao();

    uint8_t dai = 0;            /* số LED đang sáng: 0..8 */
    uint8_t dem = 0;            /* số hiện trên LED 7 thanh */
    uint8_t cham = 0;

    for (;;) {
        /* dai = 3 -> 0b11111000: 3 bit thấp bằng 0 -> D3, D4, D5 sáng */
        LED_PORT = (uint8_t)(0xFF << dai);
        led7_hien(dem, cham);

        _delay_ms(500);

        dai = (dai >= 8) ? 0 : dai + 1;
        dem = (dem >= 9) ? 0 : dem + 1;
        cham ^= 1;
    }
}
