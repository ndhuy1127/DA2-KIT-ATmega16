/*
 * Bài 08 - Chương trình kiểm tra nhanh toàn bộ Kit sau khi hàn
 *
 * Dùng khi vừa nạp được chip lần đầu, để thử lần lượt LED đơn, LED 7 thanh,
 * 4 nút, biến trở và UART mà không cần LCD.
 *
 * Hoạt động (cắm JP1, JP2; không cắm LCD):
 *   - Không nhấn nút : LED 7 thanh đếm 0..9, LED đơn PD2..PD7 chạy đuổi,
 *                      UART 9600 8N1 gửi "KIT ATmega16 OK n", trả lại ký tự nhận được.
 *   - Giữ B1         : 7 thanh hiện 1, sáng hết PD2..PD7
 *   - Giữ B2         : 7 thanh hiện 2, LED xen kẽ
 *   - Giữ B3         : 7 thanh hiện 3, LED xen kẽ ngược lại
 *   - Giữ B4         : chế độ ADC: xoay VR1 (PA0), 7 thanh hiện 0..9 kèm dấu chấm,
 *                      LED PD2..PD7 sáng thành thanh mức.
 *
 * An toàn phần cứng:
 *   - PB0..PB3 luôn là đầu vào (nút nối thẳng GND).
 *   - PA0 luôn là đầu vào (con chạy biến trở nối thẳng vào chân).
 *   - PD0 (RXD) không đặt làm đầu ra.
 */
#include "board.h"
#include "adc.h"
#include "led7.h"
#include "nut.h"
#include "uart.h"
#include <util/delay.h>

/* bit 2..7 của 'sang' ứng với LED trên PD2..PD7, bit = 1 -> LED sáng */
static void led_don(uint8_t sang)
{
    LED_PORT = (LED_PORT & (uint8_t)~LED_MASK_UART) | ((uint8_t)~sang & LED_MASK_UART);
}

int main(void)
{
    jtag_tat();

    DDRA = 0x00;
    PORTA = 0x00;
    LED_PORT = 0xFF;                /* LED tắt, PD0 kéo lên nội */
    LED_DDR = LED_MASK_UART;        /* PD2..PD7 đầu ra, PD0/PD1 để UART */
    led7_khoitao();
    nut_khoitao();
    adc_khoitao();
    uart_khoitao();

    uart_chuoi("=== Kiem tra KIT ATmega16 ===");
    uart_xuong_dong();
    uart_chuoi("Giu B1..B3: xem LED; giu B4: doc bien tro");
    uart_xuong_dong();

    uint8_t dem = 0, duoi = 0, nhip = 0;

    for (;;) {
        uint8_t nut = nut_doc();

        if (nut == 1) {
            led7_hien(1, 0);
            led_don(0xFC);
        } else if (nut == 2) {
            led7_hien(2, 0);
            led_don(0xA8);
        } else if (nut == 3) {
            led7_hien(3, 0);
            led_don(0x54);
        } else if (nut == 4) {
            uint16_t v = adc_doc(ADC_KENH_VR1);              /* 0..1023 */
            led7_hien((uint8_t)((v * 10UL) / 1024), 1);
            uint8_t muc = (uint8_t)((v * 7UL) / 1024);       /* 0..6 LED */
            uint8_t thanh = 0;
            for (uint8_t i = 0; i < muc; i++)
                thanh |= (uint8_t)(1 << (2 + i));
            led_don(thanh);
        } else {
            led7_hien(dem, 0);
            led_don((uint8_t)(1 << (2 + duoi)));
        }

        while (uart_co_du_lieu())
            uart_gui(uart_nhan());
        _delay_ms(20);

        if (++nhip >= 25) {         /* 25 x 20 ms ~ 0,5 s */
            nhip = 0;
            if (++duoi >= 6)
                duoi = 0;
            if (!nut) {
                if (++dem >= 10)
                    dem = 0;
                uart_chuoi("KIT ATmega16 OK ");
                uart_so(dem);
                uart_xuong_dong();
            }
        }
    }
}
