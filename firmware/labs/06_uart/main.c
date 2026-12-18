/*
 * Bài 06 - Giao tiếp với máy tính qua UART - USB
 * Theo ví dụ 3.5 trong tài liệu hướng dẫn của Viện.
 *
 * Yêu cầu:
 *   - UART 9600 baud, 8 bit, không chẵn lẻ, 1 stop (8N1), cứ 1 s gửi lên máy
 *     tính hai dòng:
 *         Nguyen Duc Huy, 20233448, K68
 *         Truong Dien - Dien tu, DHBK Ha Noi
 *   - LCD hiện hai dòng chữ trên và cứ 1 s dịch cả màn hình sang trái một ô
 *     để xem được hết chữ.
 *   - Thêm: ký tự nào máy tính gửi xuống thì gửi trả lại (echo) để kiểm tra
 *     chiều nhận.
 *
 * Phần cứng: module FT232RL cắm J8 (chỉnh module ở mức 5 V), LCD cắm J7, tháo JP2.
 * Trên máy tính mở Hercules/PuTTY/Terminal: cổng COM của module, 9600 8N1.
 */
#include "board.h"
#include "lcd.h"
#include "uart.h"
#include <util/delay.h>

static const char dong1[] = "Nguyen Duc Huy, 20233448, K68";
static const char dong2[] = "Truong Dien - Dien tu, DHBK Ha Noi";

int main(void)
{
    jtag_tat();

    uart_khoitao();
    lcd_khoitao();

    lcd_vitri(0, 0);
    lcd_chuoi(dong1);           /* mỗi dòng của LCD nhớ được 40 ký tự, chỉ hiện 16 */
    lcd_vitri(1, 0);
    lcd_chuoi(dong2);

    for (;;) {
        uart_chuoi(dong1);
        uart_xuong_dong();
        uart_chuoi(dong2);
        uart_xuong_dong();
        uart_xuong_dong();

        /* Chờ 1 s, trong lúc chờ vẫn trả lại các ký tự nhận được */
        for (uint8_t i = 0; i < 100; i++) {
            while (uart_co_du_lieu())
                uart_gui(uart_nhan());
            _delay_ms(10);
        }

        lcd_lenh(0x18);         /* dịch cả hai dòng sang trái 1 ô */
    }
}
