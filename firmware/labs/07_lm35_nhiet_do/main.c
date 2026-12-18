/*
 * Bài 07 - Ứng dụng: mạch đo nhiệt độ dùng LM35 (bài tổng hợp)
 *
 * Ghép các bài trước: ADC (đo), Timer1 + ngắt (nhịp đo 0,5 s), LCD (hiển thị),
 * nút nhấn có chống dội (chỉnh ngưỡng), LED đơn (cảnh báo), UART (gửi số
 * liệu lên máy tính) và EEPROM (nhớ ngưỡng khi mất điện).
 *
 * Nối dây LM35 (vỏ TO-92, nhìn mặt phẳng, chân hướng xuống: +Vs, OUT, GND):
 *   +Vs -> 5 V (J2 chân 2), GND -> GND (J2 chân 4), OUT -> PA1 (J3 chân 2).
 *   Không dùng PA0 vì PA0 đã nối con chạy biến trở VR1 và tụ C6.
 *
 * Tính nhiệt độ: LM35 ra 10 mV/°C, nên số milivôn = nhiệt độ x 10.
 *   ADC = Vin * 1024 / Vref, Vref = AVCC = 5000 mV
 *   Lấy tổng 16 lần đo: t10 = tong * 5000 / (1024 * 16)   (đơn vị 0,1 °C)
 *   Ví dụ 28 °C: Vin = 280 mV -> ADC ~ 57 -> tong ~ 917 -> t10 = 279 -> "27.9"
 *   Độ phân giải một lần đo là 5000/1024 = 4,88 mV ~ 0,49 °C; lấy trung bình
 *   chỉ làm số đỡ nhảy, màn hình hiện đến 0,1 °C.
 *
 * Hoạt động:
 *   LCD dòng 1: "Nhiet do: 27.9°C"
 *   LCD dòng 2: "Nguong:30°C  OK " hoặc "Nguong:30°C CAO!"
 *   B1 tăng ngưỡng 1 °C, B2 giảm ngưỡng 1 °C (0..99 °C), ngưỡng lưu trong EEPROM.
 *   Vượt ngưỡng: LED D5, D6, D7 (PD2..PD4) sáng nếu cắm JP1. Có trễ 0,5 °C để
 *   đèn không chớp tắt khi nhiệt độ dao động quanh ngưỡng.
 *   UART 9600 8N1, mỗi giây gửi một dòng: "T=27.9C N=30C OK".
 *
 * Phần cứng: LCD ở J7, tháo JP2; module FT232RL ở J8 nếu muốn xem trên máy tính.
 * LƯU Ý: PD5 là chân RW của LCD nên Timer1 ở bài này KHÔNG được bật đầu ra OC1A.
 */
#include "board.h"
#include "adc.h"
#include "lcd.h"
#include "nut.h"
#include "uart.h"
#include <avr/eeprom.h>
#include <avr/interrupt.h>

#define SO_MAU          16
#define NGUONG_MAC_DINH 30          /* °C */
#define TRE_X10         5           /* trễ 0,5 °C */
#define LED_CANH_BAO    ((1 << PD2) | (1 << PD3) | (1 << PD4))

#if F_CPU == 1000000UL
#define T1_CHIA   (1 << CS11)                  /* N = 8  -> 0,5 s với OCR1A = 62499 */
#elif F_CPU == 8000000UL
#define T1_CHIA   ((1 << CS11) | (1 << CS10))  /* N = 64 -> 0,5 s với OCR1A = 62499 */
#else
#error "Chỉ tính sẵn cho F_CPU = 1 MHz hoặc 8 MHz"
#endif

static uint8_t EEMEM ee_nguong = NGUONG_MAC_DINH;
static volatile uint8_t den_luc_do = 0;

ISR(TIMER1_COMPA_vect)
{
    den_luc_do = 1;
}

static void timer1_khoitao(void)
{
    TCCR1A = 0;                                 /* không dùng chân OC1A */
    OCR1A = 62499;
    TCNT1 = 0;
    TIMSK |= (1 << OCIE1A);
    TCCR1B = (1 << WGM12) | T1_CHIA;            /* CTC */
}

/* Đo nhiệt độ, trả về đơn vị 0,1 °C */
static uint16_t do_nhiet_do_x10(void)
{
    uint16_t tong = adc_doc_tong(ADC_KENH_LM35, SO_MAU);
    return (uint16_t)((uint32_t)tong * 5000UL / (1024UL * SO_MAU));
}

/* Ghi t10 thành 5 ký tự dạng " 27.9" hoặc "105.3" vào buf (không thêm '\0') */
static void dinh_dang_nhiet_do(char *buf, uint16_t t10)
{
    if (t10 > 9999)
        t10 = 9999;
    uint16_t nguyen = t10 / 10;
    buf[0] = (nguyen >= 100) ? (char)('0' + (nguyen / 100) % 10) : ' ';
    buf[1] = (nguyen >= 10) ? (char)('0' + (nguyen / 10) % 10) : ' ';
    buf[2] = (char)('0' + nguyen % 10);
    buf[3] = '.';
    buf[4] = (char)('0' + t10 % 10);
}

static void hien_nguong(uint8_t nguong, uint8_t canh_bao)
{
    lcd_vitri(1, 7);
    lcd_so(nguong, 2);
    lcd_ky_tu((char)LCD_DO);
    lcd_ky_tu('C');
    lcd_chuoi(canh_bao ? " CAO!" : "  OK ");
}

static void gui_uart(uint16_t t10, uint8_t nguong, uint8_t canh_bao)
{
    char buf[5];
    dinh_dang_nhiet_do(buf, t10);
    uart_chuoi("T=");
    for (uint8_t i = 0; i < 5; i++)
        if (buf[i] != ' ')
            uart_gui(buf[i]);
    uart_chuoi("C N=");
    uart_so(nguong);
    uart_chuoi(canh_bao ? "C CAO" : "C OK");
    uart_xuong_dong();
}

int main(void)
{
    jtag_tat();

    DDRA = 0x00;                                /* PA1 là đầu vào ADC, không pull-up */
    PORTA = 0x00;
    PORTD |= LED_CANH_BAO;                      /* LED cảnh báo tắt (mức 1) */
    DDRD |= LED_CANH_BAO;

    nut_khoitao();
    adc_khoitao();
    uart_khoitao();
    lcd_khoitao();
    timer1_khoitao();

    uint8_t nguong = eeprom_read_byte(&ee_nguong);
    if (nguong > 99)                            /* EEPROM còn trắng (0xFF) */
        nguong = NGUONG_MAC_DINH;

    uint8_t canh_bao = 0;
    uint8_t lan_do = 0;

    lcd_vitri(0, 0);
    lcd_chuoi("Nhiet do:");
    lcd_vitri(1, 0);
    lcd_chuoi("Nguong:");
    hien_nguong(nguong, canh_bao);
    uart_chuoi("Mach do nhiet do LM35 - ATmega16A");
    uart_xuong_dong();

    sei();
    den_luc_do = 1;                             /* đo ngay lần đầu */

    for (;;) {
        /* 1. Nút chỉnh ngưỡng */
        uint8_t nut = nut_vua_nhan();
        if ((nut == 1 && nguong < 99) || (nut == 2 && nguong > 0)) {
            nguong = (nut == 1) ? nguong + 1 : nguong - 1;
            eeprom_update_byte(&ee_nguong, nguong);   /* chỉ ghi khi giá trị khác */
            hien_nguong(nguong, canh_bao);
        }

        /* 2. Đến nhịp 0,5 s thì đo và cập nhật */
        if (den_luc_do) {
            den_luc_do = 0;

            uint16_t t10 = do_nhiet_do_x10();
            uint16_t nguong10 = (uint16_t)nguong * 10;

            if (!canh_bao && t10 > nguong10)
                canh_bao = 1;
            else if (canh_bao && t10 + TRE_X10 < nguong10)
                canh_bao = 0;

            if (canh_bao)
                PORTD &= (uint8_t)~LED_CANH_BAO;    /* sáng */
            else
                PORTD |= LED_CANH_BAO;              /* tắt */

            char buf[5];
            dinh_dang_nhiet_do(buf, t10);
            lcd_vitri(0, 9);
            for (uint8_t i = 0; i < 5; i++)
                lcd_ky_tu(buf[i]);
            lcd_ky_tu((char)LCD_DO);
            lcd_ky_tu('C');
            hien_nguong(nguong, canh_bao);

            if (++lan_do >= 2) {                    /* 2 x 0,5 s = 1 s */
                lan_do = 0;
                gui_uart(t10, nguong, canh_bao);
            }
        }
    }
}
