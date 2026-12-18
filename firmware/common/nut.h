/*
 * nut.h - 4 nút nhấn B1..B4 (PB0..PB3) của Kit
 *
 * Trên bo, các nút được in nhãn PB1..PB4 (và PB5 là nút Reset), nhưng
 * nút PB1 nối chân PB0, nút PB2 nối chân PB1, ... Trong code em gọi theo
 * số thứ tự nút: nút 1 = B1 = chân PB0.
 */
#ifndef NUT_H
#define NUT_H

#include <stdint.h>

/* PB0..PB3 là đầu vào, không bật pull-up nội (R3 10 kΩ đã kéo lên). */
void nut_khoitao(void);

/* Đọc tức thời: trả về 1..4 nếu nút B1..B4 đang được nhấn (ưu tiên số nhỏ),
 * 0 nếu không nhấn nút nào. Không chống dội. */
uint8_t nut_doc(void);

/* Có chống dội: chỉ trả về số nút (1..4) đúng MỘT lần ở thời điểm vừa nhấn
 * xuống, sau khi trạng thái đã ổn định 20 ms; các lần gọi khác trả về 0.
 * Gọi hàm này đều đặn trong vòng lặp chính. */
uint8_t nut_vua_nhan(void);

#endif
