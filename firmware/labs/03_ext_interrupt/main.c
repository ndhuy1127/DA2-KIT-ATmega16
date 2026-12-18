/*
 * Bài 03 - Ngắt ngoài
 *
 * Trên Kit, nút B3 nối chân PB2 - cũng là chân ngắt ngoài INT2. (INT0, INT1
 * nằm ở PD2, PD3 đang dùng cho LED đơn; muốn thử thì nối thêm nút ở đầu cắm J6.)
 *
 * Yêu cầu:
 *   - Mỗi lần nhấn B3: ngắt INT2 (sườn xuống) tăng biến đếm.
 *   - LED 7 thanh hiện hàng đơn vị của số đếm, dãy LED đơn hiện số đếm dạng
 *     nhị phân (LED sáng = bit 1).
 *   - Nhấn B1: xóa số đếm về 0 (đọc kiểu hỏi vòng, để so sánh với ngắt).
 *
 * Phần cứng: cắm JP1 và JP2.
 */
#include "board.h"
#include "led7.h"
#include "nut.h"
#include <avr/interrupt.h>
#include <util/delay.h>

static volatile uint8_t co_ngat = 0;    /* volatile: biến đổi trong ISR */

ISR(INT2_vect)
{
    co_ngat = 1;                        /* ISR càng ngắn càng tốt */
}

static void int2_khoitao(void)
{
    /* Datasheet: đổi ISC2 có thể tự sinh ngắt, nên tắt INT2 trước, đổi xong
     * thì xóa cờ INTF2 (ghi 1 để xóa) rồi mới bật lại. */
    GICR &= (uint8_t)~(1 << INT2);
    MCUCSR &= (uint8_t)~(1 << ISC2);    /* ISC2 = 0: ngắt ở sườn xuống (lúc nhấn) */
    GIFR = (1 << INTF2);
    GICR |= (1 << INT2);
}

static void hien_thi(uint8_t dem)
{
    led7_hien(dem % 10, 0);
    LED_PORT = (uint8_t)~dem;           /* LED tích cực mức thấp */
}

int main(void)
{
    jtag_tat();

    LED_PORT = 0xFF;
    LED_DDR = 0xFF;
    led7_khoitao();
    nut_khoitao();                      /* PB2 là đầu vào, R3 kéo lên */
    int2_khoitao();
    sei();                              /* bật ngắt toàn cục (bit I trong SREG) */

    uint8_t dem = 0;
    hien_thi(dem);

    for (;;) {
        if (co_ngat) {
            dem++;
            hien_thi(dem);

            /* Chống dội: chờ nhả nút rồi thêm 50 ms, xóa các cờ ngắt do tiếp
             * điểm nảy sinh ra trong lúc đó. */
            while (!(BTN_PIN & (1 << PB2)))
                ;
            _delay_ms(50);
            GIFR = (1 << INTF2);
            co_ngat = 0;
        }

        if (!(BTN_PIN & (1 << PB0))) {   /* B1: xóa số đếm */
            dem = 0;
            hien_thi(dem);
        }
    }
}
