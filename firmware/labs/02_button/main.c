/*
 * Bài 02 - Đọc trạng thái logic đầu vào số (4 nút nhấn)
 * Theo ví dụ 3.3 trong tài liệu hướng dẫn của Viện.
 *
 * Yêu cầu:
 *   - Không nhấn nút: LED đơn tắt hết, LED 7 thanh hiện 0.
 *   - Giữ nút Bx (x = 1..4): LED 7 thanh hiện x, sáng cặp LED đơn thứ x
 *     (B1: D3-D4, B2: D5-D6, B3: D7-D8, B4: D9-D10).
 *
 * Nút nối thẳng từ chân PB0..PB3 xuống GND, R3 (10 kΩ) kéo lên VCC:
 *   thả nút -> chân đọc 1, nhấn nút -> chân đọc 0.
 * Phần cứng: cắm JP1 và JP2.
 */
#include "board.h"
#include "led7.h"
#include "nut.h"
#include <util/delay.h>

int main(void)
{
    jtag_tat();

    LED_PORT = 0xFF;
    LED_DDR = 0xFF;
    led7_khoitao();
    nut_khoitao();

    for (;;) {
        uint8_t nut = nut_doc();            /* 0 hoặc 1..4 */

        led7_hien(nut, 0);
        if (nut == 0)
            LED_PORT = 0xFF;                /* tắt hết */
        else
            LED_PORT = (uint8_t)~(0x03 << (2 * (nut - 1)));   /* 2 bit = 0 -> 2 LED sáng */

        _delay_ms(10);
    }
}
