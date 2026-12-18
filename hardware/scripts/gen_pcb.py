"""Sinh PCB KiCad từ netlist schematic, xuất DSN để Freerouting đi dây, nhập SES và đổ đồng GND.

Chạy bằng Python đi kèm KiCad (có module pcbnew):
  <KiCad>/bin/python.exe hardware/scripts/gen_pcb.py place     # đặt linh kiện -> .kicad_pcb + .dsn
  java -jar freerouting.jar -de ... -do ...                  # đi dây tự động (xem hardware/README.md)
  <KiCad>/bin/python.exe hardware/scripts/gen_pcb.py finish    # nhập .ses, đổ đồng GND, lưu
"""
import os
import sys

import pcbnew

sys.path.insert(0, os.path.dirname(__file__))
from sexpr import parse, find, find_all  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
KDIR = os.path.normpath(os.path.join(HERE, '..', 'kicad'))
NETLIST = os.path.join(KDIR, 'KIT-ATmega16.net')
PCB = os.path.join(KDIR, 'KIT-ATmega16.kicad_pcb')
DSN = os.path.join(KDIR, 'KIT-ATmega16.dsn')
SES = os.path.join(KDIR, 'KIT-ATmega16.ses')
FP_DIR = os.environ.get('KICAD_FOOTPRINTS',
                        r'C:\Users\ndhuy\AppData\Local\Programs\KiCad\10.0\share\kicad\footprints')

OX, OY = 100.0, 50.0           # gốc bo trên trang
W, H = 110.0, 95.0             # kích thước bo (mm), gần đúng tỉ lệ Kit của Viện
# net nguồn đi dây to: xác định theo chân của IC1 (VIN, GND, +5V) và anode D1 (sau jack)
POWER_PINS = [('IC1', '1'), ('IC1', '2'), ('IC1', '3'), ('D1', '2')]

# ref: (x, y, góc) tính theo mm từ góc trên-trái của bo, gốc footprint là chân 1.
# Bố trí theo mạch in của Viện: nguồn ở cạnh trên, nút nhấn bên trái, IC2 ở giữa,
# header PB/PD bên trái và PA/PC bên phải IC2, LCD J7 + LED 7 thanh bên phải, dãy LED + UART ở cạnh dưới.
PLACE = {
    # lỗ bắt vít, lỗ tản nhiệt
    'H1': (4, 4, 0), 'H2': (106, 4, 0), 'H3': (4, 91, 0), 'H4': (106, 91, 0), 'H5': (51.54, 5, 0),
    # nguồn
    'J1': (19, 15, 270), 'D1': (27, 15, 90), 'C1': (31.8, 10, 0), 'IC1': (49, 12, 0),
    'C2': (60.5, 10, 0), 'C3': (58, 18.5, 0), 'R1': (71, 12, 90), 'D2': (75, 5, 0),
    # biến trở ADC
    'VR1': (88, 12, 0), 'C6': (84, 18.5, 0),
    # nút nhấn, reset
    'PB1': (3.5, 15, 0), 'PB2': (3.5, 24.5, 0), 'PB3': (3.5, 34, 0), 'PB4': (3.5, 43.5, 0),
    'R2': (14, 54, 0), 'PB5': (3.5, 57, 0), 'C7': (22, 61, 0),
    # ISP, header cổng, trở kéo lên
    'J2': (21, 35, 0), 'J4': (33, 23, 0), 'R3': (38, 22, 270), 'J6': (33, 52, 0),
    'J3': (67, 23, 0), 'J5': (67, 49, 0),
    # vi điều khiển và lân cận
    'IC2': (44, 24, 0), 'XT1': (38.6, 56, 90), 'C9': (36.5, 62, 0), 'C8': (36.5, 65.5, 0),
    'C5': (63, 45.5, 90), 'C4': (63, 51.5, 90),
    # LCD
    'J7': (80, 42, 0), 'R5': (75, 86, 90),
    # LED 7 thanh
    'JP2': (104, 22, 0), 'D11': (89, 65, 90),
    'R13': (88.5, 42, 90), 'R12': (92, 42, 90), 'R11': (97, 42, 90), 'R10': (100.5, 42, 90),
    'R6': (88.5, 74, 90), 'R7': (92, 74, 90), 'R8': (97, 74, 90), 'R9': (100.5, 74, 90),
    # dãy LED, UART
    'R4': (36, 87, 180), 'JP1': (40, 88, 90), 'J8': (47, 88, 90),
    'R14': (52, 82, 90), 'R15': (56, 82, 90),
}
for i in range(8):
    PLACE[f'D{3 + i}'] = (6 + 3.5 * i, 78, 90)

# vị trí chữ Reference (dx, dy so với chân 1, chữ nằm ngang cỡ 0.9 mm) cho chỗ linh kiện xếp sát nhau
REF_POS = {'R1': (0, 2.6), 'R5': (-2.6, -1.27), 'R14': (0, 2.6), 'R15': (0, 2.6),
           'C4': (0, 1.9), 'C5': (0, -4.0), 'D1': (0, 2.6), 'C8': (4.6, 0), 'C9': (4.6, 0),
           'R4': (-10.16, 2.4), 'JP1': (1.27, 2.4), 'J8': (6.35, 2.4)}
for k in range(4):
    REF_POS[f'R{10 + k}'] = (0, -4.6)
    REF_POS[f'R{6 + k}'] = (0, 2.6)
for i in range(8):
    REF_POS[f'D{3 + i}'] = (0, -5.7)


def mm(v):
    return pcbnew.FromMM(v)


def pt(x, y):
    return pcbnew.VECTOR2I(mm(OX + x), mm(OY + y))


def field(comp, name):
    for f in find_all(find(comp, 'fields'), 'field'):
        if find(f, 'name')[1] == name:
            return f[2] if len(f) > 2 else ''
    return ''


def read_netlist():
    tree = parse(open(NETLIST, encoding='utf-8').read())
    comps = []
    for c in find_all(find(tree, 'components'), 'comp'):
        comps.append(dict(ref=find(c, 'ref')[1], value=find(c, 'value')[1],
                          fp=find(c, 'footprint')[1], uuid=find(c, 'tstamps')[1],
                          desc=field(c, 'Description')))
    nets = {}
    for n in find_all(find(tree, 'nets'), 'net'):
        name = find(n, 'name')[1]
        for node in find_all(n, 'node'):
            nets[(find(node, 'ref')[1], find(node, 'pin')[1])] = name
    return comps, nets


def setup_rules(board, power_nets):
    ds = board.GetDesignSettings()
    ns = ds.m_NetSettings
    default = ns.GetDefaultNetclass()
    default.SetClearance(mm(0.3))
    default.SetTrackWidth(mm(0.4))
    default.SetViaDiameter(mm(1.0))
    default.SetViaDrill(mm(0.5))
    power = pcbnew.NETCLASS('Power')
    power.SetClearance(mm(0.3))
    power.SetTrackWidth(mm(0.8))
    power.SetViaDiameter(mm(1.2))
    power.SetViaDrill(mm(0.6))
    ns.SetNetclass('Power', power)
    for net in power_nets:
        ns.SetNetclassPatternAssignment(net, 'Power')
    ds.m_MinClearance = mm(0.2)
    ds.m_TrackMinWidth = mm(0.25)
    ds.m_CopperEdgeClearance = mm(0.3)


def edge(board):
    corners = [(0, 0), (W, 0), (W, H), (0, H)]
    for a, b in zip(corners, corners[1:] + corners[:1]):
        s = pcbnew.PCB_SHAPE(board)
        s.SetShape(pcbnew.SHAPE_T_SEGMENT)
        s.SetStart(pt(*a))
        s.SetEnd(pt(*b))
        s.SetLayer(pcbnew.Edge_Cuts)
        s.SetWidth(mm(0.1))
        board.Add(s)


def silk_text(board, text, x, y, size=1.5):
    t = pcbnew.PCB_TEXT(board)
    t.SetText(text)
    t.SetPosition(pt(x, y))
    t.SetLayer(pcbnew.F_SilkS)
    t.SetTextSize(pcbnew.VECTOR2I(mm(size), mm(size)))
    t.SetTextThickness(mm(size * 0.15))
    board.Add(t)


def place():
    comps, pin_nets = read_netlist()
    board = pcbnew.NewBoard(PCB)
    setup_rules(board, sorted({pin_nets[p] for p in POWER_PINS}))

    netinfo = {}
    for name in sorted(set(pin_nets.values())):
        ni = pcbnew.NETINFO_ITEM(board, name)
        board.Add(ni)
        netinfo[name] = ni

    for c in comps:
        lib, name = c['fp'].split(':')
        fp = pcbnew.FootprintLoad(os.path.join(FP_DIR, lib + '.pretty'), name)
        if fp is None:
            raise SystemExit(f"Không tìm thấy footprint {c['fp']}")
        fp.SetFPID(pcbnew.LIB_ID(lib, name))
        fp.SetReference(c['ref'])
        fp.SetValue(c['value'])
        fp.SetPath(pcbnew.KIID_PATH('/' + c['uuid']))
        fp.GetField(pcbnew.FIELD_T_DESCRIPTION).SetText(c['desc'])
        x, y, rot = PLACE[c['ref']]
        board.Add(fp)
        fp.SetPosition(pt(x, y))
        fp.SetOrientationDegrees(rot)
        for pad in fp.Pads():
            net = pin_nets.get((c['ref'], pad.GetNumber()))
            if net:
                pad.SetNet(netinfo[net])
        ref = fp.Reference()
        if c['ref'].startswith('H'):
            ref.SetVisible(False)           # lỗ bắt vít không cần in tên
        elif c['ref'] in REF_POS:
            dx, dy = REF_POS[c['ref']]
            ref.SetPosition(pt(x + dx, y + dy))
            ref.SetTextAngleDegrees(0)
            ref.SetTextSize(pcbnew.VECTOR2I(mm(0.9), mm(0.9)))
            ref.SetTextThickness(mm(0.15))

    edge(board)
    silk_text(board, 'KIT AVR ATmega16', 91, 83.5, 1.5)
    silk_text(board, 'SET - HUST', 91, 86.5, 1.2)
    silk_text(board, 'Nguyen Duc Huy - 20233448', 91, 89, 1.0)
    board.Save(PCB)
    pcbnew.ExportSpecctraDSN(board, DSN)
    print('Đã ghi', PCB, 'và', DSN)


def gnd_zone(board, layer):
    gnd = board.FindNet('GND')
    z = pcbnew.ZONE(board)
    z.SetLayer(layer)
    z.SetNet(gnd)
    z.SetLocalClearance(mm(0.4))
    z.SetMinThickness(mm(0.3))
    z.SetPadConnection(pcbnew.ZONE_CONNECTION_THERMAL)
    z.SetIslandRemovalMode(pcbnew.ISLAND_REMOVAL_MODE_ALWAYS)
    z.SetThermalReliefGap(mm(0.5))
    z.SetThermalReliefSpokeWidth(mm(0.5))
    ol = z.Outline()
    ol.NewOutline()
    m = 0.5
    for x, y in [(m, m), (W - m, m), (W - m, H - m), (m, H - m)]:
        ol.Append(mm(OX + x), mm(OY + y))
    board.Add(z)


# Pad GND bị kẹp giữa các đường mạch, thermal relief chỉ ra được 1 nan -> nối đặc vào vùng đồng
SOLID_PADS = []


def finish():
    board = pcbnew.LoadBoard(PCB)
    for ref, num in SOLID_PADS:
        for pad in board.FindFootprintByReference(ref).Pads():
            if pad.GetNumber() == num:
                pad.SetLocalZoneConnection(pcbnew.ZONE_CONNECTION_FULL)
    if not pcbnew.ImportSpecctraSES(board, SES):
        raise SystemExit('Nhập SES thất bại')
    gnd_zone(board, pcbnew.F_Cu)
    gnd_zone(board, pcbnew.B_Cu)
    pcbnew.ZONE_FILLER(board).Fill(board.Zones())
    board.Save(PCB)
    print('Đã nhập', SES, 'và đổ đồng GND')


if __name__ == '__main__':
    {'place': place, 'finish': finish}[sys.argv[1]]()
