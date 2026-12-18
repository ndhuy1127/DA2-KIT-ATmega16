/*
 * led7.c - Hiển thị một chữ số trên LED 7 thanh của Kit
 *
 * Các thanh nối lộn xộn trên PORTC (a=PC5, b=PC4, c=PC2, d=PC1, e=PC0,
 * f=PC6, g=PC7, dot=PC3) vì đi dây cho gọn trên mạch in. Bảng ma_so[] ghi
 * theo tên thanh nên đọc dễ hơn là viết thẳng số nhị phân như code mẫu.
 * LED là anode chung: chân xuống 0 thì thanh sáng, nên khi xuất phải đảo bit.
 */
#include "board.h"
#include "led7.h"

static const uint8_t ma_so[10] = {
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F,          /* 0 */
    SEG_B | SEG_C,                                          /* 1 */
    SEG_A | SEG_B | SEG_G | SEG_E | SEG_D,                  /* 2 */
    SEG_A | SEG_B | SEG_G | SEG_C | SEG_D,                  /* 3 */
    SEG_F | SEG_G | SEG_B | SEG_C,                          /* 4 */
    SEG_A | SEG_F | SEG_G | SEG_C | SEG_D,                  /* 5 */
    SEG_A | SEG_F | SEG_G | SEG_E | SEG_C | SEG_D,          /* 6 */
    SEG_A | SEG_B | SEG_C,                                  /* 7 */
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F | SEG_G,  /* 8 */
    SEG_A | SEG_B | SEG_C | SEG_D | SEG_F | SEG_G,          /* 9 */
};

void led7_khoitao(void)
{
    SEG_PORT = 0xFF;            /* tất cả mức 1 -> tắt hết */
    SEG_DDR = 0xFF;
}

uint8_t led7_ma(uint8_t so)
{
    return (so < 10) ? ma_so[so] : 0;
}

void led7_hien(uint8_t so, uint8_t cham)
{
    uint8_t sang = led7_ma(so);
    if (cham)
        sang |= SEG_DOT;
    SEG_PORT = (uint8_t)~sang;  /* tích cực mức thấp */
}
