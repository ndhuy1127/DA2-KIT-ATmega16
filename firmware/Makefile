# Build toàn bộ bài lab cho ATmega16 trên Kit của Viện (mặc định RC nội 1 MHz)
#   make                          -> build tất cả, file .hex nằm trong build/
#   make flash LAB=01_gpio_led    -> nạp 1 bài qua USBasp
#   make fuses                    -> ghi fuse: thạch anh ngoài 8 MHz, tắt JTAG
#                                    (khi đó build lại với F_CPU=8000000UL)

MCU      := atmega16
F_CPU    ?= 1000000UL
CC       := avr-gcc
OBJCOPY  := avr-objcopy
SIZE     := avr-size
AVRDUDE  := avrdude
PROG     := usbasp

CFLAGS   := -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -std=gnu11 -Wall -Wextra -Werror \
            -ffunction-sections -fdata-sections -Icommon
LDFLAGS  := -Wl,--gc-sections

# Liệt kê tường minh (không dùng $(wildcard)): make bản Windows lỗi readdir khi
# đường dẫn thư mục có dấu tiếng Việt, ví dụ "D:/Đồ án 2/...".
LABS     := 00_kit_test 01_gpio_led 02_button 03_ext_interrupt 04_timer \
            05_adc_lcd 06_uart 07_lm35_nhiet_do 08_test_kit
COMMON   := common/adc.c common/lcd.c common/led7.c common/nut.c common/uart.c
HEADERS  := common/board.h common/adc.h common/lcd.h common/led7.h common/nut.h common/uart.h
HEXES    := $(addprefix build/,$(addsuffix .hex,$(LABS)))

# Fuse ATmega16:
#   LFUSE 0xFF: CKSEL = 1111, SUT = 11 -> thạch anh ngoài 3..8 MHz, khởi động chậm
#   HFUSE 0xD9: OCDEN=1, JTAGEN=1 (tắt JTAG để dùng PC2..PC5), SPIEN=0 (giữ ISP),
#               CKOPT=1 (đủ cho thạch anh <= 8 MHz), EESAVE=1, BOOTSZ=00, BOOTRST=1
LFUSE    := 0xFF
HFUSE    := 0xD9

.PHONY: all clean flash fuses
.SECONDARY:

all: $(HEXES)

build/%.elf: labs/%/main.c $(COMMON) $(HEADERS) | build
	$(CC) $(CFLAGS) $(LDFLAGS) -o $@ $(filter %.c,$^)
	$(SIZE) $@

build/%.hex: build/%.elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

build:
	mkdir -p build

flash: build/$(LAB).hex
	$(AVRDUDE) -c $(PROG) -p m16 -B 32 -U flash:w:$<:i

fuses:
	$(AVRDUDE) -c $(PROG) -p m16 -B 32 -U lfuse:w:$(LFUSE):m -U hfuse:w:$(HFUSE):m

clean:
	rm -rf build
