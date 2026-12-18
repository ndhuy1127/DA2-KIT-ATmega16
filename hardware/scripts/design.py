"""Dữ liệu thiết kế Kit phát triển AVR (ATmega16) của Viện Điện tử - Viễn thông, ĐHBK Hà Nội.

Mạch được vẽ lại trên KiCad 10 theo tài liệu kỹ thuật của Viện (sơ đồ nguyên lý Hình 1,
mạch in Hình 2). Ký hiệu linh kiện và giá trị giữ đúng như tài liệu gốc.

Đây là nguồn dữ liệu duy nhất của mạch nguyên lý. gen_schematic.py đọc file này
để sinh hardware/kicad/KIT-ATmega16.kicad_sch; check_netlist.py so sánh netlist
KiCad xuất ra với bảng net ở đây.

Quy ước net:
  "+5V", "GND"      -> vẽ bằng power symbol (VCC trong tài liệu gốc là +5V)
  "~TEN"            -> nối bằng dây trực tiếp giữa các chân (các chân phải thẳng hàng)
  None              -> chân bỏ trống, đặt cờ no-connect
  tên khác          -> nối bằng nhãn (label) cùng tên
  (tên, d)          -> như trên nhưng đoạn dây ra dài d mm (tránh chồng ký hiệu)
Tọa độ schematic tính bằng mm, gốc ở góc trên-trái, y hướng xuống.
"""

FP = {
    'R': 'Resistor_THT:R_Axial_DIN0207_L6.3mm_D2.5mm_P7.62mm_Horizontal',
    'RV': 'Resistor_THT:R_Axial_DIN0207_L6.3mm_D2.5mm_P2.54mm_Vertical',   # điện trở dựng đứng
    'RN': 'Resistor_THT:R_Array_SIP9',
    'C': 'Capacitor_THT:C_Disc_D3.0mm_W1.6mm_P2.50mm',
    'CP10': 'Capacitor_THT:CP_Radial_D10.0mm_P5.00mm',
    'CP5': 'Capacitor_THT:CP_Radial_D5.0mm_P2.00mm',
    'LED5': 'LED_THT:LED_D5.0mm',
    'LEDR': 'LED_THT:LED_Rectangular_W5.0mm_H2.0mm',
    'SW': 'Button_Switch_THT:SW_PUSH_6mm',
    'H2': 'Connector_PinHeader_2.54mm:PinHeader_1x02_P2.54mm_Vertical',
    'H8': 'Connector_PinHeader_2.54mm:PinHeader_1x08_P2.54mm_Vertical',
    'H16': 'Connector_PinHeader_2.54mm:PinHeader_1x16_P2.54mm_Vertical',
}

COMPONENTS = []


def add(ref, lib, value, fp, x, y, pins, rot=0, desc='', in_bom=True):
    COMPONENTS.append(dict(ref=ref, lib=lib, value=value, fp=fp, x=x, y=y,
                           rot=rot, pins=pins, desc=desc, in_bom=in_bom))


# ---------------------------------------------------------------- Khối nguồn
add('J1', 'Connector:Barrel_Jack_Switch', 'DC 9-12V', 'Connector_BarrelJack:BarrelJack_Horizontal',
    30.48, 220.98, {'1': '~VJACK', '3': 'GND', '2': 'GND'}, desc='Jack nguồn DC 5.5/2.1 mm')
add('D1', 'Diode:1N4007', '1N4007', 'Diode_THT:D_DO-41_SOD81_P10.16mm_Horizontal',
    50.8, 218.44, {'2': '~VJACK', '1': 'VIN'}, rot=180, desc='Chống cắm ngược cực')
add('C1', 'Device:C_Polarized', '1000uF/25V', FP['CP10'], 66.04, 226.06, {'1': 'VIN', '2': 'GND'})
add('IC1', 'Regulator_Linear:L7805', 'LM7805', 'Package_TO_SOT_THT:TO-220-3_Vertical',
    88.9, 218.44, {'1': 'VIN', '2': 'GND', '3': '+5V'}, desc='Ổn áp 5 V, lắp tản nhiệt')
add('C2', 'Device:C_Polarized', '1000uF/16V', FP['CP10'], 106.68, 226.06, {'1': '+5V', '2': 'GND'})
add('C3', 'Device:C', '100nF', FP['C'], 121.92, 226.06, {'1': '+5V', '2': 'GND'})
add('R1', 'Device:R', '1k', FP['RV'], 134.62, 223.52, {'1': '+5V', '2': '~LED_PWR'})
add('D2', 'Device:LED', 'LED 5mm', FP['LED5'], 134.62, 233.68, {'2': '~LED_PWR', '1': 'GND'},
    rot=90, desc='Báo nguồn')
add('#FLG01', 'power:PWR_FLAG', 'PWR_FLAG', '', 63.5, 203.2, {'1': 'VIN'})
add('#FLG02', 'power:PWR_FLAG', 'PWR_FLAG', '', 76.2, 203.2, {'1': 'GND'})

# ------------------------------------------------------------------- MCU
MCU_PINS = {'9': 'RESET', '10': '+5V', '11': 'GND', '31': 'GND', '12': 'XTAL2', '13': 'XTAL1',
            '30': ('+5V', 7.62), '32': 'AREF'}           # AVCC nối thẳng VCC
for i in range(8):
    MCU_PINS[str(40 - i)] = f'PA{i}'
    MCU_PINS[str(1 + i)] = f'PB{i}'
    MCU_PINS[str(22 + i)] = f'PC{i}'
    MCU_PINS[str(14 + i)] = f'PD{i}'
add('IC2', 'MCU_Microchip_ATmega:ATmega16A-P', 'ATmega16', 'Package_DIP:DIP-40_W15.24mm_Socket',
    190.5, 139.7, MCU_PINS, desc='Cắm trên đế DIP-40')
add('C4', 'Device:C', '100nF', FP['C'], 172.72, 68.58, {'1': '+5V', '2': 'GND'}, desc='Tụ thoát VCC')
add('C5', 'Device:C', '100nF', FP['C'], 152.4, 160.02, {'1': 'AREF', '2': 'GND'})

# ------------------------------------------------------------ Reset, thạch anh
add('R2', 'Device:R', '10k', FP['R'], 114.3, 101.6, {'1': '+5V', '2': 'RESET'})
add('C7', 'Device:C_Polarized', '10uF', FP['CP5'], 124.46, 101.6, {'1': 'RESET', '2': 'GND'})
add('XT1', 'Device:Crystal', '8MHz', 'Crystal:Crystal_HC49-4H_Vertical',
    152.4, 127.0, {'1': 'XTAL1', '2': 'XTAL2'})
add('C9', 'Device:C', '22pF', FP['C'], 139.7, 139.7, {'1': 'XTAL1', '2': 'GND'})
add('C8', 'Device:C', '22pF', FP['C'], 165.1, 139.7, {'1': 'XTAL2', '2': 'GND'})

# ------------------------------------------------------- Biến trở ADC0
add('VR1', 'Device:R_Potentiometer', '10k', 'Potentiometer_THT:Potentiometer_Bourns_3296W_Vertical',
    241.3, 68.58, {'3': '+5V', '2': 'PA0', '1': 'GND'}, rot=180, desc='Biến trở tinh chỉnh 3296W')
add('C6', 'Device:C', '100nF', FP['C'], 220.98, 71.12, {'1': 'PA0', '2': 'GND'})

# ---------------------------------------------- Trở kéo lên PORTB, nút nhấn
RN3 = {'1': '+5V'}
RN3.update({str(k + 2): f'PB{k}' for k in range(8)})
add('R3', 'Device:R_Network08', '10k', FP['RN'], 139.7, 73.66, RN3, desc='Điện trở thanh A09-103')
for k in range(5):
    net = 'RESET' if k == 4 else f'PB{k}'
    add(f'PB{k + 1}', 'Switch:SW_Push', 'Reset' if k == 4 else f'B{k + 1}', FP['SW'],
        25.4 + 17.78 * k, 139.7, {'1': net, '2': 'GND'}, rot=270)

# ------------------------------------------------------------ Mạch nạp ISP
add('J2', 'Connector_Generic:Conn_02x05_Odd_Even', 'Prog.', 'Connector_IDC:IDC-Header_2x05_P2.54mm_Vertical',
    50.8, 55.88, {'1': 'PB5', '2': '+5V', '3': None, '4': 'GND', '5': 'RESET',
                  '6': 'GND', '7': 'PB7', '8': 'GND', '9': 'PB6', '10': 'GND'},
    desc='1 MOSI, 5 RESET, 7 SCK, 9 MISO')

# ------------------------------------------------------- Header các cổng
for k, port in enumerate('ABCD'):
    add(f'J{3 + k}', 'Connector_Generic:Conn_01x08', f'P{port}', FP['H8'],
        269.24, 96.52 + 27.94 * k, {str(i + 1): f'P{port}{i}' for i in range(8)})

# ------------------------------------------------------------- UART-USB
add('J8', 'Connector_Generic:Conn_01x06', 'UART-USB', 'Connector_PinSocket_2.54mm:PinSocket_1x06_P2.54mm_Vertical',
    393.7, 50.8, {'1': None, '2': 'FT_RX', '3': 'FT_TX', '4': '+5V', '5': None, '6': 'GND'},
    desc='Cắm module FT232RL')
add('R14', 'Device:R', '100', FP['RV'], 358.14, 45.72, {'1': 'PD1', '2': 'FT_RX'}, rot=90)
add('R15', 'Device:R', '100', FP['RV'], 358.14, 55.88, {'1': 'PD0', '2': 'FT_TX'}, rot=90)

# ------------------------------------------------------------- LCD 1602
LCD = {'1': ('GND', 15.24), '2': ('+5V', 7.62), '3': 'LCD_V0', '4': 'PD6', '5': 'PD5', '6': 'PD7',
       '15': None, '16': None}
LCD.update({str(7 + i): f'PC{i}' for i in range(8)})
add('J7', 'Connector_Generic:Conn_01x16', 'LCD 1602', FP['H16'], 393.7, 99.06, LCD,
    desc='RS=PD6, RW=PD5, E=PD7, D0..D7=PORTC')
add('R5', 'Device:R', '1k', FP['RV'], 363.22, 91.44, {'1': 'LCD_V0', '2': 'GND'},
    desc='Cố định độ tương phản')

# -------------------------------------------------- Dãy 8 LED trên PORTD
add('JP1', 'Connector_Generic:Conn_01x02', 'JP1', FP['H2'], 314.96, 139.7,
    {'1': '+5V', '2': 'LED_COM'}, desc='Cắm jumper để bật dãy LED')
RN4 = {'1': 'LED_COM'}
RN4.update({str(9 - i): f'LED{i}' for i in range(8)})      # R4.9 -> D3 (PD0) ... R4.2 -> D10 (PD7)
add('R4', 'Device:R_Network08', '1k', FP['RN'], 332.74, 144.78, RN4, desc='Điện trở thanh A09-102')
for i in range(8):
    add(f'D{3 + i}', 'Device:LED', 'LED', FP['LEDR'], 350.52 + 10.16 * (i % 4), 157.48 + 22.86 * (i // 4),
        {'2': f'LED{i}', '1': f'PD{i}'}, rot=90, desc='LED dẹt 2x5x7 mm, sáng mức 0')

# ------------------------------------------------- LED 7 thanh trên PORTC
add('JP2', 'Connector_Generic:Conn_01x02', 'JP2', FP['H2'], 314.96, 200.66,
    {'1': '+5V', '2': 'SEG_COM'}, desc='Cắm jumper để bật LED 7 thanh')
SEG = ['E', 'D', 'C', 'DP', 'B', 'A', 'F', 'G']             # PC0..PC7 qua R6..R13
for i, s in enumerate(SEG):
    add(f'R{6 + i}', 'Device:R', '1k', FP['RV'], 327.66 + 7.62 * i, 203.2, {'1': f'PC{i}', '2': f'SEG_{s}'})
add('D11', 'Display_Character:LTS-6960HR', '7-Seg. LED', 'Display_7Segment:7SegmentLED_LTS6760_LTS6780',
    358.14, 233.68, {'1': 'SEG_E', '2': 'SEG_D', '3': 'SEG_COM', '4': 'SEG_C', '5': 'SEG_DP',
                    '6': 'SEG_B', '7': 'SEG_A', '8': 'SEG_COM', '9': 'SEG_F', '10': 'SEG_G'},
    desc='LED 7 thanh 0.56 inch, anode chung')

# ------------------------------------------------- Lỗ bắt vít, lỗ tản nhiệt
for k in range(5):
    add(f'H{k + 1}', 'Mechanical:MountingHole', 'Heatsink hole' if k == 4 else 'Hole',
        'MountingHole:MountingHole_3.2mm_M3', 165.1 + 12.7 * k, 233.68, {}, in_bom=False)
