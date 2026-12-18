/*
 * board.h - Phân chân Kit phát triển AVR của Viện Điện tử - Viễn thông (ĐHBK Hà Nội)
 *
 * Lấy theo "Hình 1 - Sơ đồ nguyên lý mạch Kit" trong tài liệu kỹ thuật của Viện
 * và đã kiểm tra lại trên bo em hàn. Bảng đầy đủ ở docs/tuan-02/pinmap.md.
 *
 *   LED đơn D3..D10  : PD0..PD7, anode chung qua R4 (1 kΩ) lên VCC khi cắm JP1
 *                      -> TÍCH CỰC MỨC THẤP (ghi 0 thì LED sáng)
 *   LED 7 thanh D11  : PORTC qua R6..R13 (1 kΩ), anode chung lên VCC khi cắm JP2
 *                      a=PC5 b=PC4 c=PC2 d=PC1 e=PC0 f=PC6 g=PC7 dot=PC3, tích cực mức thấp
 *   Nút B1..B4       : PB0..PB3, kéo lên bằng R3 (10 kΩ), nhấn thì về 0
 *   Biến trở VR1     : PA0 (ADC0), có tụ C6 100 nF
 *   LCD1602 (J7)     : RS=PD6, RW=PD5, E=PD7, D0..D7=PC0..PC7 (dùng 4 bit D4..D7=PC4..PC7)
 *   UART (J8)        : PD0=RXD, PD1=TXD, qua R15/R14 100 Ω tới module FT232RL
 *   ISP (J2)         : MOSI=PB5, MISO=PB6, SCK=PB7, RESET
 *   Cảm biến LM35    : chân OUT cắm vào PA1 (ADC1) qua đầu cắm J3
 *
 * Xung nhịp: chip đang để fuse xuất xưởng LFUSE=0xE1, HFUSE=0x99
 *   -> RC nội 1 MHz, JTAG đang bật. Vì vậy F_CPU mặc định là 1 MHz và mọi bài
 *   đều gọi jtag_tat() ở đầu main() để lấy lại PC2..PC5.
 *   Nếu sau này ghi fuse 0xFF/0xD9 (thạch anh 8 MHz, tắt JTAG) thì build với
 *   -DF_CPU=8000000UL, không phải sửa code.
 */
#ifndef BOARD_H
#define BOARD_H

#ifndef F_CPU
#define F_CPU 1000000UL
#endif

#include <avr/io.h>
#include <stdint.h>

/* ---------------- LED đơn: PORTD, tích cực mức thấp ---------------- */
#define LED_DDR        DDRD
#define LED_PORT       PORTD
/* PD0, PD1 là RXD/TXD của UART. Bài nào dùng UART thì chỉ được điều khiển
 * 6 LED trên PD2..PD7, không được đặt PD0 làm đầu ra. */
#define LED_MASK_UART  0xFC

/* ---------------- LED 7 thanh: PORTC, tích cực mức thấp ------------ */
#define SEG_DDR        DDRC
#define SEG_PORT       PORTC
#define SEG_A          (1 << PC5)
#define SEG_B          (1 << PC4)
#define SEG_C          (1 << PC2)
#define SEG_D          (1 << PC1)
#define SEG_E          (1 << PC0)
#define SEG_F          (1 << PC6)
#define SEG_G          (1 << PC7)
#define SEG_DOT        (1 << PC3)

/* ---------------- Nút nhấn B1..B4: PB0..PB3 ------------------------ */
#define BTN_DDR        DDRB
#define BTN_PIN        PINB
#define BTN_MASK       0x0F          /* PB0..PB3 */
/* Nút nối thẳng xuống GND nên PB0..PB3 PHẢI luôn là đầu vào.
 * Đặt làm đầu ra mức 1 rồi nhấn nút là chập VCC - GND qua chân chip. */

/* ---------------- ADC ---------------------------------------------- */
#define ADC_KENH_VR1   0             /* PA0: biến trở VR1 */
#define ADC_KENH_LM35  1             /* PA1: cảm biến LM35 */

/* ---------------- LCD1602 chế độ 4 bit ----------------------------- */
#define LCD_DATA_DDR   DDRC
#define LCD_DATA_PORT  PORTC          /* D4..D7 = PC4..PC7 */
#define LCD_CTRL_DDR   DDRD
#define LCD_CTRL_PORT  PORTD
#define LCD_RS         PD6
#define LCD_RW         PD5
#define LCD_E          PD7
/* LCD dùng chung PORTC với LED 7 thanh và PD5..PD7 với LED D8..D10:
 * khi chạy bài có LCD thì THÁO JP2 (và JP1 nếu không cần LED). */

/* ---------------- UART --------------------------------------------- */
#define UART_BAUD      9600UL

/* Tắt JTAG bằng phần mềm: ghi bit JTD vào MCUCSR hai lần liên tiếp trong
 * vòng 4 chu kỳ máy (datasheet ATmega16A, mục "MCU Control and Status
 * Register"). Đọc MCUCSR trước để giữ nguyên bit ISC2 của ngắt INT2. */
static inline void jtag_tat(void)
{
    uint8_t m = MCUCSR | (1 << JTD);
    MCUCSR = m;
    MCUCSR = m;
}

#endif /* BOARD_H */
