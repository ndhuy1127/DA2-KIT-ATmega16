/*
 * nut.c - Đọc nút nhấn có chống dội
 *
 * Tiếp điểm cơ khí khi nhấn/nhả sẽ nảy vài ms (dội phím), chip đọc nhanh nên
 * thấy như bị nhấn nhiều lần. Cách chống dội ở đây: thấy trạng thái thay đổi
 * thì chờ 20 ms rồi đọc lại, vẫn giữ nguyên mới công nhận.
 */
#include "board.h"
#include "nut.h"
#include <util/delay.h>

void nut_khoitao(void)
{
    BTN_DDR &= (uint8_t)~BTN_MASK;   /* PB0..PB3 là đầu vào */
    PORTB &= (uint8_t)~BTN_MASK;     /* không bật pull-up nội */
}

uint8_t nut_doc(void)
{
    uint8_t nhan = (uint8_t)~BTN_PIN & BTN_MASK;   /* nhấn = 0 nên đảo bit */
    for (uint8_t i = 0; i < 4; i++) {
        if (nhan & (1 << i))
            return i + 1;
    }
    return 0;
}

uint8_t nut_vua_nhan(void)
{
    static uint8_t truoc = 0;        /* nút đã công nhận ở lần trước */
    uint8_t bay_gio = nut_doc();

    if (bay_gio == truoc)
        return 0;

    _delay_ms(20);                   /* chờ hết dội */
    if (nut_doc() != bay_gio)
        return 0;                    /* vẫn đang nảy, bỏ qua lần này */

    truoc = bay_gio;
    return bay_gio;                  /* 0 nếu vừa nhả, 1..4 nếu vừa nhấn */
}
