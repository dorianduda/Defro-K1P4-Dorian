#!/usr/bin/env python3
import os
import math
import zipfile
import json

PCB_DIR = "/home/dorian/ANTIGRAVITY/defro_k1p4_wemos/pcb"
os.makedirs(PCB_DIR, exist_ok=True)

BOARD_W = 70.0
BOARD_H = 50.0
CORNER_R = 3.0

NETS = {
    "GND": 1,
    "+12V_RAW": 2,
    "+12V_PROT": 3,
    "+5V": 4,
    "+3V3": 5,
    "RJ_PIN1": 6,
    "RJ_PIN3": 7,
    "RJ_PIN4": 8,
    "RJ_PIN6": 9,
    "BOILER_TX": 10,
    "BOILER_RX": 11,
    "WEMOS_RX_D5": 12,
    "WEMOS_TX_D6": 13,
    "WEMOS_D1_SCL": 14,
    "WEMOS_D2_SDA": 15,
    "LED_SERIES": 16,
}

PADS = [
    # Mounting Holes M3 (3.2mm drill, 6.0mm pad)
    {"id": "H1", "net": "GND", "x": 4.0, "y": 4.0, "drill": 3.2, "size": 6.0, "shape": "circle"},
    {"id": "H2", "net": "GND", "x": 66.0, "y": 4.0, "drill": 3.2, "size": 6.0, "shape": "circle"},
    {"id": "H3", "net": "GND", "x": 4.0, "y": 46.0, "drill": 3.2, "size": 6.0, "shape": "circle"},
    {"id": "H4", "net": "GND", "x": 66.0, "y": 46.0, "drill": 3.2, "size": 6.0, "shape": "circle"},

    # J1: RJ12 6P6C Pins
    {"id": "J1_1", "net": "RJ_PIN1", "x": 11.0, "y": 18.65, "drill": 0.9, "size": 1.7, "shape": "rect"},
    {"id": "J1_2", "net": "GND",     "x": 11.0, "y": 21.19, "drill": 0.9, "size": 1.7, "shape": "circle"},
    {"id": "J1_3", "net": "RJ_PIN3", "x": 11.0, "y": 23.73, "drill": 0.9, "size": 1.7, "shape": "circle"},
    {"id": "J1_4", "net": "RJ_PIN4", "x": 11.0, "y": 26.27, "drill": 0.9, "size": 1.7, "shape": "circle"},
    {"id": "J1_5", "net": "GND",     "x": 11.0, "y": 28.81, "drill": 0.9, "size": 1.7, "shape": "circle"},
    {"id": "J1_6", "net": "RJ_PIN6", "x": 11.0, "y": 31.35, "drill": 0.9, "size": 1.7, "shape": "circle"},
    # RJ12 side retention holes (mechanical)
    {"id": "J1_M1", "net": "", "x": 8.0, "y": 16.0, "drill": 3.2, "size": 3.4, "shape": "circle"},
    {"id": "J1_M2", "net": "", "x": 8.0, "y": 34.0, "drill": 3.2, "size": 3.4, "shape": "circle"},

    # JP1 (PWR 12V Selection: Pin 1 vs Pin 6)
    {"id": "JP1_1", "net": "RJ_PIN1",   "x": 16.0, "y": 7.46,  "drill": 1.0, "size": 1.8, "shape": "rect"},
    {"id": "JP1_2", "net": "+12V_RAW",  "x": 16.0, "y": 10.00, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "JP1_3", "net": "RJ_PIN6",   "x": 16.0, "y": 12.54, "drill": 1.0, "size": 1.8, "shape": "circle"},

    # JP2 (Boiler RX Selection: Pin 6 vs Pin 1)
    {"id": "JP2_1", "net": "RJ_PIN6",   "x": 16.0, "y": 17.46, "drill": 1.0, "size": 1.8, "shape": "rect"},
    {"id": "JP2_2", "net": "BOILER_RX", "x": 16.0, "y": 20.00, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "JP2_3", "net": "RJ_PIN1",   "x": 16.0, "y": 22.54, "drill": 1.0, "size": 1.8, "shape": "circle"},

    # JP3 (Boiler TX Selection: Pin 4 vs Pin 3)
    {"id": "JP3_1", "net": "RJ_PIN4",   "x": 16.0, "y": 27.46, "drill": 1.0, "size": 1.8, "shape": "rect"},
    {"id": "JP3_2", "net": "BOILER_TX", "x": 16.0, "y": 30.00, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "JP3_3", "net": "RJ_PIN3",   "x": 16.0, "y": 32.54, "drill": 1.0, "size": 1.8, "shape": "circle"},

    # JP4 (Boiler GND Selection: Pin 3 vs Pin 4)
    {"id": "JP4_1", "net": "RJ_PIN3",   "x": 16.0, "y": 37.46, "drill": 1.0, "size": 1.8, "shape": "rect"},
    {"id": "JP4_2", "net": "GND",       "x": 16.0, "y": 40.00, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "JP4_3", "net": "RJ_PIN4",   "x": 16.0, "y": 42.54, "drill": 1.0, "size": 1.8, "shape": "circle"},

    # D1 (Schottky Diode 1N5819 / SS14)
    {"id": "D1_A", "net": "+12V_RAW",  "x": 22.0, "y": 8.0,  "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "D1_K", "net": "+12V_PROT", "x": 27.0, "y": 8.0,  "drill": 1.0, "size": 1.8, "shape": "rect"},

    # C1 (100uF / 25V)
    {"id": "C1_P", "net": "+12V_PROT", "x": 27.0, "y": 12.00, "drill": 0.8, "size": 1.6, "shape": "rect"},
    {"id": "C1_N", "net": "GND",       "x": 27.0, "y": 14.54, "drill": 0.8, "size": 1.6, "shape": "circle"},

    # MOD2 (Mini-360 Step-Down Module)
    {"id": "M360_INP",  "net": "+12V_PROT", "x": 23.0, "y": 5.5,  "drill": 1.1, "size": 2.0, "shape": "rect"},
    {"id": "M360_INM",  "net": "GND",       "x": 23.0, "y": 15.0, "drill": 1.1, "size": 2.0, "shape": "circle"},
    {"id": "M360_OUTP", "net": "+5V",       "x": 35.0, "y": 5.5,  "drill": 1.1, "size": 2.0, "shape": "rect"},
    {"id": "M360_OUTM", "net": "GND",       "x": 35.0, "y": 15.0, "drill": 1.1, "size": 2.0, "shape": "circle"},

    # C2 (220uF / 10V)
    {"id": "C2_P", "net": "+5V", "x": 38.0, "y": 8.00,  "drill": 0.8, "size": 1.6, "shape": "rect"},
    {"id": "C2_N", "net": "GND", "x": 38.0, "y": 10.54, "drill": 0.8, "size": 1.6, "shape": "circle"},

    # R1 (1k Resistor for LED)
    {"id": "R1_1", "net": "+5V",        "x": 38.0, "y": 13.5, "drill": 0.8, "size": 1.6, "shape": "circle"},
    {"id": "R1_2", "net": "LED_SERIES", "x": 41.0, "y": 13.5, "drill": 0.8, "size": 1.6, "shape": "circle"},

    # LED1 (Green 5V Power Indicator)
    {"id": "LED1_A", "net": "LED_SERIES", "x": 43.5, "y": 13.5, "drill": 0.8, "size": 1.6, "shape": "rect"},
    {"id": "LED1_K", "net": "GND",        "x": 46.0, "y": 13.5, "drill": 0.8, "size": 1.6, "shape": "circle"},

    # MOD3 (4-Channel Level Shifter Module)
    # HV Side (5V) at X = 22.0 mm
    {"id": "LS_HV",  "net": "+5V",       "x": 22.0, "y": 24.00, "drill": 1.0, "size": 1.8, "shape": "rect"},
    {"id": "LS_GND1","net": "GND",       "x": 22.0, "y": 26.54, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "LS_HV1", "net": "BOILER_TX", "x": 22.0, "y": 29.08, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "LS_HV2", "net": "BOILER_RX", "x": 22.0, "y": 31.62, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "LS_HV3", "net": "",          "x": 22.0, "y": 34.16, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "LS_HV4", "net": "",          "x": 22.0, "y": 36.70, "drill": 1.0, "size": 1.8, "shape": "circle"},

    # LV Side (3.3V) at X = 33.0 mm
    {"id": "LS_LV",  "net": "+3V3",        "x": 33.0, "y": 24.00, "drill": 1.0, "size": 1.8, "shape": "rect"},
    {"id": "LS_GND2","net": "GND",         "x": 33.0, "y": 26.54, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "LS_LV1", "net": "WEMOS_RX_D5", "x": 33.0, "y": 29.08, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "LS_LV2", "net": "WEMOS_TX_D6", "x": 33.0, "y": 31.62, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "LS_LV3", "net": "",           "x": 33.0, "y": 34.16, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "LS_LV4", "net": "",           "x": 33.0, "y": 36.70, "drill": 1.0, "size": 1.8, "shape": "circle"},

    # MOD1 (Wemos D1 Mini Socket)
    # Left Header (J_WEM_L) at X = 42.0 mm
    {"id": "WEM_D0",  "net": "",            "x": 42.0, "y": 20.00, "drill": 1.0, "size": 1.8, "shape": "rect"},
    {"id": "WEM_D5",  "net": "WEMOS_RX_D5", "x": 42.0, "y": 22.54, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "WEM_D6",  "net": "WEMOS_TX_D6", "x": 42.0, "y": 25.08, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "WEM_D7",  "net": "",            "x": 42.0, "y": 27.62, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "WEM_D8",  "net": "",            "x": 42.0, "y": 30.16, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "WEM_3V3", "net": "+3V3",        "x": 42.0, "y": 32.70, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "WEM_RST", "net": "",            "x": 42.0, "y": 35.24, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "WEM_GND1","net": "GND",         "x": 42.0, "y": 37.78, "drill": 1.0, "size": 1.8, "shape": "circle"},

    # Right Header (J_WEM_R) at X = 64.86 mm
    {"id": "WEM_TX",  "net": "",             "x": 64.86, "y": 20.00, "drill": 1.0, "size": 1.8, "shape": "rect"},
    {"id": "WEM_RX",  "net": "",             "x": 64.86, "y": 22.54, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "WEM_D1",  "net": "WEMOS_D1_SCL", "x": 64.86, "y": 25.08, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "WEM_D2",  "net": "WEMOS_D2_SDA", "x": 64.86, "y": 27.62, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "WEM_D3",  "net": "",             "x": 64.86, "y": 30.16, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "WEM_D4",  "net": "",             "x": 64.86, "y": 32.70, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "WEM_GND2","net": "GND",          "x": 64.86, "y": 35.24, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "WEM_5V",  "net": "+5V",          "x": 64.86, "y": 37.78, "drill": 1.0, "size": 1.8, "shape": "circle"},

    # J_AUX (I2C Expansion Header 1x4 at bottom)
    {"id": "AUX_3V3","net": "+3V3",        "x": 48.00, "y": 45.0, "drill": 1.0, "size": 1.8, "shape": "rect"},
    {"id": "AUX_GND","net": "GND",         "x": 50.54, "y": 45.0, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "AUX_SCL","net": "WEMOS_D1_SCL","x": 53.08, "y": 45.0, "drill": 1.0, "size": 1.8, "shape": "circle"},
    {"id": "AUX_SDA","net": "WEMOS_D2_SDA","x": 55.62, "y": 45.0, "drill": 1.0, "size": 1.8, "shape": "circle"},
]

TRACKS = [
    # RJ12 to Jumpers
    {"net": "RJ_PIN1", "layer": "F.Cu", "w": 0.4, "pts": [(11.0, 18.65), (13.5, 18.65), (13.5, 7.46), (16.0, 7.46)]},
    {"net": "RJ_PIN1", "layer": "F.Cu", "w": 0.4, "pts": [(13.5, 18.65), (13.5, 22.54), (16.0, 22.54)]},
    {"net": "RJ_PIN6", "layer": "F.Cu", "w": 0.4, "pts": [(11.0, 31.35), (13.5, 31.35), (13.5, 17.46), (16.0, 17.46)]},
    {"net": "RJ_PIN6", "layer": "F.Cu", "w": 0.4, "pts": [(13.5, 31.35), (13.5, 12.54), (16.0, 12.54)]},
    {"net": "RJ_PIN4", "layer": "F.Cu", "w": 0.4, "pts": [(11.0, 26.27), (14.0, 26.27), (14.0, 27.46), (16.0, 27.46)]},
    {"net": "RJ_PIN4", "layer": "F.Cu", "w": 0.4, "pts": [(14.0, 26.27), (14.0, 42.54), (16.0, 42.54)]},
    {"net": "RJ_PIN3", "layer": "F.Cu", "w": 0.4, "pts": [(11.0, 23.73), (14.5, 23.73), (14.5, 32.54), (16.0, 32.54)]},
    {"net": "RJ_PIN3", "layer": "F.Cu", "w": 0.4, "pts": [(14.5, 23.73), (14.5, 37.46), (16.0, 37.46)]},

    # Jumpers to Logic & Power
    {"net": "+12V_RAW", "layer": "F.Cu", "w": 0.8, "pts": [(16.0, 10.0), (19.0, 10.0), (19.0, 8.0), (22.0, 8.0)]},
    {"net": "+12V_PROT","layer": "F.Cu", "w": 0.8, "pts": [(27.0, 8.0), (27.0, 5.5), (23.0, 5.5)]},
    {"net": "+12V_PROT","layer": "F.Cu", "w": 0.8, "pts": [(27.0, 8.0), (27.0, 12.0)]},

    # Level Shifter HV Connections
    {"net": "BOILER_TX", "layer": "F.Cu", "w": 0.4, "pts": [(16.0, 30.0), (19.0, 30.0), (19.0, 29.08), (22.0, 29.08)]},
    {"net": "BOILER_RX", "layer": "F.Cu", "w": 0.4, "pts": [(16.0, 20.0), (19.0, 20.0), (19.0, 31.62), (22.0, 31.62)]},

    # 5V Power Distribution
    {"net": "+5V", "layer": "F.Cu", "w": 0.8, "pts": [(35.0, 5.5), (38.0, 5.5), (38.0, 8.0)]},
    {"net": "+5V", "layer": "F.Cu", "w": 0.8, "pts": [(38.0, 8.0), (38.0, 13.5)]},
    {"net": "+5V", "layer": "F.Cu", "w": 0.8, "pts": [(35.0, 5.5), (35.0, 21.0), (22.0, 21.0), (22.0, 24.0)]},
    {"net": "+5V", "layer": "F.Cu", "w": 0.8, "pts": [(35.0, 5.5), (60.0, 5.5), (60.0, 37.78), (64.86, 37.78)]},

    # LED Indicator Trace
    {"net": "LED_SERIES", "layer": "F.Cu", "w": 0.4, "pts": [(41.0, 13.5), (43.5, 13.5)]},

    # 3.3V Power Distribution
    {"net": "+3V3", "layer": "F.Cu", "w": 0.6, "pts": [(42.0, 32.70), (38.0, 32.70), (38.0, 24.00), (33.0, 24.00)]},
    {"net": "+3V3", "layer": "F.Cu", "w": 0.6, "pts": [(42.0, 32.70), (45.0, 32.70), (45.0, 45.00), (48.0, 45.00)]},

    # Signals: Level Shifter LV to Wemos Pins
    {"net": "WEMOS_RX_D5", "layer": "F.Cu", "w": 0.35, "pts": [(33.0, 29.08), (37.0, 29.08), (37.0, 22.54), (42.0, 22.54)]},
    {"net": "WEMOS_TX_D6", "layer": "F.Cu", "w": 0.35, "pts": [(33.0, 31.62), (37.5, 31.62), (37.5, 25.08), (42.0, 25.08)]},

    # I2C Extension Signals
    {"net": "WEMOS_D1_SCL", "layer": "F.Cu", "w": 0.35, "pts": [(64.86, 25.08), (62.0, 25.08), (62.0, 42.0), (53.08, 42.0), (53.08, 45.0)]},
    {"net": "WEMOS_D2_SDA", "layer": "F.Cu", "w": 0.35, "pts": [(64.86, 27.62), (61.0, 27.62), (61.0, 43.0), (55.62, 43.0), (55.62, 45.0)]},

    # Ground Links (Top & Bottom)
    {"net": "GND", "layer": "B.Cu", "w": 0.8, "pts": [(16.0, 40.0), (22.0, 40.0), (22.0, 26.54)]},
    {"net": "GND", "layer": "B.Cu", "w": 0.8, "pts": [(23.0, 15.0), (27.0, 15.0), (27.0, 14.54)]},
    {"net": "GND", "layer": "B.Cu", "w": 0.8, "pts": [(35.0, 15.0), (38.0, 15.0), (38.0, 10.54)]},
    {"net": "GND", "layer": "B.Cu", "w": 0.8, "pts": [(38.0, 15.0), (46.0, 15.0), (46.0, 13.5)]},
    {"net": "GND", "layer": "B.Cu", "w": 0.8, "pts": [(33.0, 26.54), (42.0, 26.54), (42.0, 37.78)]},
    {"net": "GND", "layer": "B.Cu", "w": 0.8, "pts": [(42.0, 37.78), (42.0, 45.0), (50.54, 45.0)]},
    {"net": "GND", "layer": "B.Cu", "w": 0.8, "pts": [(50.54, 45.0), (64.86, 45.0), (64.86, 35.24)]},
]

print(f"[*] Defined {len(PADS)} pads and {len(TRACKS)} routed traces.")

def generate_kicad_pcb(path):
    lines = [
        '(kicad_pcb (version 20221018) (generator "antigravity_pcb_gen")',
        '  (general (thickness 1.6))',
        '  (paper "A4")',
        '  (layers',
        '    (0 "F.Cu" signal)',
        '    (31 "B.Cu" signal)',
        '    (36 "B.SilkS" user "B.Silkscreen")',
        '    (37 "F.SilkS" user "F.Silkscreen")',
        '    (38 "B.Mask" user)',
        '    (39 "F.Mask" user)',
        '    (44 "Edge.Cuts" user)',
        '    (47 "F.CrtYd" user "F.Courtyard")',
        '  )',
        '  (setup',
        '    (pad_to_mask_clearance 0.05)',
        '    (solder_mask_min_width 0.1)',
        '  )',
    ]

    # Nets
    lines.append('  (net 0 "")')
    for name, num in NETS.items():
        lines.append(f'  (net {num} "{name}")')

    # Board Outline (Edge.Cuts) with rounded corners
    r = CORNER_R
    w = BOARD_W
    h = BOARD_H
    lines.extend([
        f'  (gr_line (start {r} 0) (end {w-r} 0) (layer "Edge.Cuts") (width 0.15))',
        f'  (gr_arc (start {w-r} {r}) (mid {w - r*(1 - math.cos(math.pi/4))} {r*(1 - math.sin(math.pi/4))}) (end {w} {r}) (layer "Edge.Cuts") (width 0.15))',
        f'  (gr_line (start {w} {r}) (end {w} {h-r}) (layer "Edge.Cuts") (width 0.15))',
        f'  (gr_arc (start {w-r} {h-r}) (mid {w - r*(1 - math.cos(math.pi/4))} {h - r*(1 - math.sin(math.pi/4))}) (end {w-r} {h}) (layer "Edge.Cuts") (width 0.15))',
        f'  (gr_line (start {w-r} {h}) (end {r} {h}) (layer "Edge.Cuts") (width 0.15))',
        f'  (gr_arc (start {r} {h-r}) (mid {r*(1 - math.cos(math.pi/4))} {h - r*(1 - math.sin(math.pi/4))}) (end 0 {h-r}) (layer "Edge.Cuts") (width 0.15))',
        f'  (gr_line (start 0 {h-r}) (end 0 {r}) (layer "Edge.Cuts") (width 0.15))',
        f'  (gr_arc (start {r} {r}) (mid {r*(1 - math.cos(math.pi/4))} {r*(1 - math.sin(math.pi/4))}) (end {r} 0) (layer "Edge.Cuts") (width 0.15))',
    ])

    # Silkscreen text and component outlines
    lines.extend([
        '  (gr_text "DEFRO K1P4 WiFi RS-UART v1.0" (at 35.0 2.5) (layer "F.SilkS") (effects (font (size 1.2 1.2) (thickness 0.15))))',
        '  (gr_text "ESP8266 WEMOS D1 MINI INTERFACE" (at 35.0 48.0) (layer "F.SilkS") (effects (font (size 0.9 0.9) (thickness 0.12))))',
        '  (gr_text "RJ12 6P6C" (at 8.0 12.0) (layer "F.SilkS") (effects (font (size 0.8 0.8) (thickness 0.12))))',
        '  (gr_text "JP1:PWR" (at 16.0 5.5) (layer "F.SilkS") (effects (font (size 0.8 0.8) (thickness 0.12))))',
        '  (gr_text "JP2:RX" (at 16.0 15.5) (layer "F.SilkS") (effects (font (size 0.8 0.8) (thickness 0.12))))',
        '  (gr_text "JP3:TX" (at 16.0 25.5) (layer "F.SilkS") (effects (font (size 0.8 0.8) (thickness 0.12))))',
        '  (gr_text "JP4:GND" (at 16.0 35.5) (layer "F.SilkS") (effects (font (size 0.8 0.8) (thickness 0.12))))',
        '  (gr_text "MINI-360 STEP-DOWN" (at 29.0 4.0) (layer "F.SilkS") (effects (font (size 0.8 0.8) (thickness 0.12))))',
        '  (gr_text "LEVEL SHIFTER 4CH" (at 27.5 22.0) (layer "F.SilkS") (effects (font (size 0.8 0.8) (thickness 0.12))))',
        '  (gr_text "WEMOS D1 MINI" (at 53.4 18.0) (layer "F.SilkS") (effects (font (size 1.0 1.0) (thickness 0.15))))',
        '  (gr_text "I2C / AUX" (at 52.0 48.0) (layer "F.SilkS") (effects (font (size 0.8 0.8) (thickness 0.12))))',
        # Outlines
        '  (gr_rect (start 2.0 14.5) (end 13.0 35.5) (layer "F.SilkS") (width 0.15) (fill none))', # RJ12 outline
        '  (gr_rect (start 21.0 4.5) (end 37.0 16.5) (layer "F.SilkS") (width 0.15) (fill none))', # Mini-360
        '  (gr_rect (start 20.5 22.5) (end 34.5 38.0) (layer "F.SilkS") (width 0.15) (fill none))', # Level Shifter
        '  (gr_rect (start 40.0 18.5) (end 67.0 40.0) (layer "F.SilkS") (width 0.15) (fill none))', # Wemos D1 Mini
    ])

    # Footprints / Pads
    for p in PADS:
        net_num = NETS.get(p["net"], 0)
        net_name = p["net"]
        shape_kicad = "rect" if p["shape"] == "rect" else "circle"
        lines.append(f'  (footprint "Antigravity:Pad_{p["id"]}" (layer "F.Cu")')
        lines.append(f'    (at {p["x"]} {p["y"]})')
        lines.append(f'    (pad "1" thru_hole {shape_kicad} (at 0 0) (size {p["size"]} {p["size"]}) (drill {p["drill"]}) (layers "*.Cu" "*.Mask") (net {net_num} "{net_name}"))')
        lines.append('  )')

    # Tracks
    for t in TRACKS:
        net_num = NETS.get(t["net"], 0)
        w = t["w"]
        layer = t["layer"]
        pts = t["pts"]
        for i in range(len(pts) - 1):
            p1 = pts[i]
            p2 = pts[i+1]
            lines.append(f'  (segment (start {p1[0]} {p1[1]}) (end {p2[0]} {p2[1]}) (width {w}) (layer "{layer}") (net {net_num}))')

    # Bottom Ground Zone Fill
    lines.extend([
        '  (zone (net 1) (net_name "GND") (layer "B.Cu") (tstamp "gnd_zone") (hatch edge 0.5)',
        '    (priority 0)',
        '    (connect_pads (clearance 0.35))',
        '    (min_thickness 0.25)',
        '    (filled_areas_thickness yes)',
        '    (polygon',
        f'      (pts (xy 1.0 1.0) (xy {w-1.0} 1.0) (xy {w-1.0} {h-1.0}) (xy 1.0 {h-1.0}))',
        '    )',
        '  )',
    ])

    lines.append(')')

    with open(path, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))
    print(f"[+] KiCad PCB generated: {path}")

generate_kicad_pcb(os.path.join(PCB_DIR, "defro_k1p4_interface.kicad_pcb"))

def generate_kicad_sch(path):
    content = f'''(kicad_sch (version 20230121) (generator "antigravity_sch_gen")
  (paper "A4")
  (title_block
    (title "DEFRO K1P4 WiFi RS-UART Interface")
    (company "Dorian Duda / Open Source")
    (rev "1.0")
    (comment 1 "Tech Sterowniki Defro K1P4 ESP8266 Wemos D1 Mini Shield")
  )
  (lib_symbols
    (symbol "Device:R" (pin_numbers hide) (pin_names (offset 0)) (in_bom yes) (on_board yes)
      (property "Reference" "R" (at 2.0 0 90))
      (property "Value" "1k" (at -2.0 0 90))
      (symbol "R_1_1"
        (rectangle (start -1.0 -2.5) (end 1.0 2.5) (stroke (width 0.25)))
        (pin passive line (at 0 3.81 270) (length 1.31) (name "~"))
        (pin passive line (at 0 -3.81 90) (length 1.31) (name "~"))
      )
    )
    (symbol "Device:LED" (pin_numbers hide) (pin_names (offset 0)) (in_bom yes) (on_board yes)
      (property "Reference" "D" (at 2.0 0 90))
      (property "Value" "LED_GREEN" (at -2.0 0 90))
      (symbol "LED_1_1"
        (polyline (pts (xy -1.27 -1.27) (xy 1.27 0) (xy -1.27 1.27) (xy -1.27 -1.27)))
        (polyline (pts (xy 1.27 -1.27) (xy 1.27 1.27)))
        (pin passive line (at -3.81 0 0) (length 2.54) (name "A"))
        (pin passive line (at 3.81 0 180) (length 2.54) (name "K"))
      )
    )
  )
  (sheet_instances
    (path "/" (page "1"))
  )
)
'''
    with open(path, "w", encoding="utf-8") as f:
        f.write(content)
    print(f"[+] KiCad Schematic generated: {path}")

def generate_kicad_pro(path):
    pro = {
        "meta": {"filename": "defro_k1p4_interface.kicad_pro", "version": 1},
        "project": {"files": ["defro_k1p4_interface.kicad_sch", "defro_k1p4_interface.kicad_pcb"]},
        "pcbnew": {"last_paths": {"gencad": "", "idf": "", "netlist": "", "plot": "", "pos": "", "vrml": ""}}
    }
    with open(path, "w", encoding="utf-8") as f:
        json.dump(pro, f, indent=2)
    print(f"[+] KiCad Project generated: {path}")

def generate_easyeda_json(path):
    easyeda_doc = {
        "head": {
            "docType": "2",
            "editorVersion": "6.5.40",
            "c_para": {
                "name": "DEFRO K1P4 WiFi RS-UART Interface",
                "author": "Dorian Duda",
                "version": "1.0",
                "board_width": BOARD_W,
                "board_height": BOARD_H
            }
        },
        "canvas": f"CA~{BOARD_W*10}~{BOARD_H*10}~#0a5c36~yes~#0e7545~10~10~line~0.2~mm~10~none~0~none~none~yes~yes~#FFFFFF~",
        "layers": [
            "1~TopLayer~#e63946~true~true~true~",
            "2~BottomLayer~#457b9d~true~true~true~",
            "3~TopSilkLayer~#f1faee~true~true~true~",
            "4~BottomSilkLayer~#a8dadc~true~true~true~",
            "5~TopPasteMaskLayer~#808080~true~true~false~",
            "6~BottomPasteMaskLayer~#808080~true~true~false~",
            "7~TopSolderMaskLayer~#0a5c36~true~true~true~",
            "8~BottomSolderMaskLayer~#0a5c36~true~true~true~",
            "10~BoardOutline~#ffb703~true~true~true~"
        ],
        "components": [
            {"ref": "J1", "name": "RJ12_6P6C", "x": 11.0, "y": 25.0, "desc": "Gniazdo RJ12 komunikacji z piecem Tech"},
            {"ref": "JP1", "name": "PINHEAD_1X3", "x": 16.0, "y": 10.0, "desc": "Zworka PWR 12V (Pin 1 vs Pin 6)"},
            {"ref": "JP2", "name": "PINHEAD_1X3", "x": 16.0, "y": 20.0, "desc": "Zworka RX Kotła (Pin 6 vs Pin 1)"},
            {"ref": "JP3", "name": "PINHEAD_1X3", "x": 16.0, "y": 30.0, "desc": "Zworka TX Kotła (Pin 4 vs Pin 3)"},
            {"ref": "JP4", "name": "PINHEAD_1X3", "x": 16.0, "y": 40.0, "desc": "Zworka GND Kotła (Pin 3 vs Pin 4)"},
            {"ref": "D1", "name": "1N5819_SS14", "x": 24.5, "y": 8.0, "desc": "Dioda zabezpieczająca Schottky"},
            {"ref": "C1", "name": "100uF_25V", "x": 27.0, "y": 13.0, "desc": "Kondensator wejściowy DC"},
            {"ref": "MOD2", "name": "MINI360_STEPDOWN", "x": 29.0, "y": 10.0, "desc": "Moduł przetwornicy Step-Down 12V->5V"},
            {"ref": "C2", "name": "220uF_10V", "x": 38.0, "y": 9.0, "desc": "Kondensator buforowy 5V"},
            {"ref": "R1", "name": "1k_0805_THT", "x": 39.5, "y": 13.5, "desc": "Rezystor diody LED"},
            {"ref": "LED1", "name": "LED_GREEN_3MM", "x": 44.5, "y": 13.5, "desc": "Dioda LED zasilania 5V"},
            {"ref": "MOD3", "name": "LEVEL_SHIFTER_4CH", "x": 27.5, "y": 30.0, "desc": "Konwerter poziomów 3.3V/5V"},
            {"ref": "MOD1", "name": "WEMOS_D1_MINI", "x": 53.4, "y": 28.0, "desc": "Płytka ESP8266 Wemos D1 Mini"},
            {"ref": "J_AUX", "name": "I2C_AUX_1X4", "x": 51.8, "y": 45.0, "desc": "Złącze rozszerzeń I2C / 1-Wire"}
        ],
        "nets": NETS
    }
    with open(path, "w", encoding="utf-8") as f:
        json.dump(easyeda_doc, f, indent=2)
    print(f"[+] EasyEDA JSON generated: {path}")

generate_kicad_sch(os.path.join(PCB_DIR, "defro_k1p4_interface.kicad_sch"))
generate_kicad_pro(os.path.join(PCB_DIR, "defro_k1p4_interface.kicad_pro"))
generate_easyeda_json(os.path.join(PCB_DIR, "defro_k1p4_easyeda.json"))

def generate_gerbers():
    gerber_dir = os.path.join(PCB_DIR, "gerbers")
    os.makedirs(gerber_dir, exist_ok=True)

    def to_gerber_coord(val):
        # 4.6 metric format: 1 mm = 1,000,000
        return f"{int(round(val * 1000000)):010d}"

    # 1. Edge_Cuts (Board Outline)
    edge_lines = [
        "G04 Board Outline*",
        "%FSLAX46Y46*%",
        "%MOMM*%",
        "%LPD*%",
        "%ADD10C,0.150000*%",
        "D10*",
    ]
    # Outline box with rounded corners
    pts = [
        (CORNER_R, 0), (BOARD_W - CORNER_R, 0),
        (BOARD_W, CORNER_R), (BOARD_W, BOARD_H - CORNER_R),
        (BOARD_W - CORNER_R, BOARD_H), (CORNER_R, BOARD_H),
        (0, BOARD_H - CORNER_R), (0, CORNER_R), (CORNER_R, 0)
    ]
    edge_lines.append(f"X{to_gerber_coord(pts[0][0])}Y{to_gerber_coord(pts[0][1])}D02*")
    for pt in pts[1:]:
        edge_lines.append(f"X{to_gerber_coord(pt[0])}Y{to_gerber_coord(pt[1])}D01*")
    edge_lines.append("M02*")

    with open(os.path.join(gerber_dir, "defro_k1p4_interface-Edge_Cuts.gm1"), "w") as f:
        f.write("\n".join(edge_lines))

    # 2. Excellon Drill File (.drl)
    tools = {
        0.8: "T01",
        0.9: "T02",
        1.0: "T03",
        1.1: "T04",
        3.2: "T05"
    }
    drill_lines = [
        "M48",
        "; Layer: PTH Drill",
        "METRIC,LZ",
        "T01C0.800",
        "T02C0.900",
        "T03C1.000",
        "T04C1.100",
        "T05C3.200",
        "%",
        "G05",
    ]
    for d, tool in tools.items():
        drill_lines.append(f"{tool}*")
        for p in PADS:
            if abs(p["drill"] - d) < 0.05:
                # Excellon format: 3.3 decimal mm format
                x_str = f"{p['x']:07.3f}".replace(".", "")
                y_str = f"{p['y']:07.3f}".replace(".", "")
                drill_lines.append(f"X{x_str}Y{y_str}")
    drill_lines.append("M30")

    with open(os.path.join(gerber_dir, "defro_k1p4_interface-PTH.drl"), "w") as f:
        f.write("\n".join(drill_lines))

    # 3. Top Copper (.gtl)
    gtl_lines = [
        "G04 Top Copper*",
        "%FSLAX46Y46*%",
        "%MOMM*%",
        "%LPD*%",
        "%ADD10C,0.350000*%", # 0.35mm track
        "%ADD11C,0.400000*%", # 0.40mm track
        "%ADD12C,0.600000*%", # 0.60mm track
        "%ADD13C,0.800000*%", # 0.80mm track
        "%ADD20C,1.600000*%", # round pad 1.6
        "%ADD21R,1.600000X1.600000*%", # rect pad 1.6
        "%ADD22C,1.700000*%", # round pad 1.7
        "%ADD23R,1.700000X1.700000*%", # rect pad 1.7
        "%ADD24C,1.800000*%", # round pad 1.8
        "%ADD25R,1.800000X1.800000*%", # rect pad 1.8
        "%ADD26C,2.000000*%", # round pad 2.0
        "%ADD27R,2.000000X2.000000*%", # rect pad 2.0
        "%ADD28C,6.000000*%", # hole pad 6.0
    ]

    # Pads on Top Copper
    for p in PADS:
        s = p["size"]
        sh = p["shape"]
        ap = "D24" # default 1.8 circle
        if s <= 1.65:
            ap = "D21" if sh == "rect" else "D20"
        elif s <= 1.75:
            ap = "D23" if sh == "rect" else "D22"
        elif s <= 1.85:
            ap = "D25" if sh == "rect" else "D24"
        elif s <= 2.1:
            ap = "D27" if sh == "rect" else "D26"
        elif s >= 5.0:
            ap = "D28"
        gtl_lines.append(f"{ap}*")
        gtl_lines.append(f"X{to_gerber_coord(p['x'])}Y{to_gerber_coord(p['y'])}D03*")

    # Tracks on Top Copper
    for t in TRACKS:
        if t["layer"] == "F.Cu":
            w = t["w"]
            ap = "D10"
            if w >= 0.75:
                ap = "D13"
            elif w >= 0.55:
                ap = "D12"
            elif w >= 0.38:
                ap = "D11"
            gtl_lines.append(f"{ap}*")
            pts = t["pts"]
            gtl_lines.append(f"X{to_gerber_coord(pts[0][0])}Y{to_gerber_coord(pts[0][1])}D02*")
            for pt in pts[1:]:
                gtl_lines.append(f"X{to_gerber_coord(pt[0])}Y{to_gerber_coord(pt[1])}D01*")

    gtl_lines.append("M02*")
    with open(os.path.join(gerber_dir, "defro_k1p4_interface-F_Cu.gtl"), "w") as f:
        f.write("\n".join(gtl_lines))

    # 4. Bottom Copper (.gbl)
    gbl_lines = [
        "G04 Bottom Copper*",
        "%FSLAX46Y46*%",
        "%MOMM*%",
        "%LPD*%",
        "%ADD13C,0.800000*%",
        "%ADD20C,1.600000*%",
        "%ADD21R,1.600000X1.600000*%",
        "%ADD22C,1.700000*%",
        "%ADD23R,1.700000X1.700000*%",
        "%ADD24C,1.800000*%",
        "%ADD25R,1.800000X1.800000*%",
        "%ADD26C,2.000000*%",
        "%ADD27R,2.000000X2.000000*%",
        "%ADD28C,6.000000*%",
    ]
    for p in PADS:
        s = p["size"]
        sh = p["shape"]
        ap = "D24"
        if s <= 1.65:
            ap = "D21" if sh == "rect" else "D20"
        elif s <= 1.75:
            ap = "D23" if sh == "rect" else "D22"
        elif s <= 1.85:
            ap = "D25" if sh == "rect" else "D24"
        elif s <= 2.1:
            ap = "D27" if sh == "rect" else "D26"
        elif s >= 5.0:
            ap = "D28"
        gbl_lines.append(f"{ap}*")
        gbl_lines.append(f"X{to_gerber_coord(p['x'])}Y{to_gerber_coord(p['y'])}D03*")

    for t in TRACKS:
        if t["layer"] == "B.Cu":
            gbl_lines.append("D13*")
            pts = t["pts"]
            gbl_lines.append(f"X{to_gerber_coord(pts[0][0])}Y{to_gerber_coord(pts[0][1])}D02*")
            for pt in pts[1:]:
                gbl_lines.append(f"X{to_gerber_coord(pt[0])}Y{to_gerber_coord(pt[1])}D01*")

    gbl_lines.append("M02*")
    with open(os.path.join(gerber_dir, "defro_k1p4_interface-B_Cu.gbl"), "w") as f:
        f.write("\n".join(gbl_lines))

    # 5. Solder Masks (Top: .gts, Bottom: .gbs)
    for mask_ext in ["gts", "gbs"]:
        mask_lines = [
            f"G04 Solder Mask {mask_ext}*",
            "%FSLAX46Y46*%",
            "%MOMM*%",
            "%LPD*%",
            "%ADD30C,1.750000*%",
            "%ADD31R,1.750000X1.750000*%",
            "%ADD32C,1.850000*%",
            "%ADD33R,1.850000X1.850000*%",
            "%ADD34C,1.950000*%",
            "%ADD35R,1.950000X1.950000*%",
            "%ADD36C,2.150000*%",
            "%ADD37R,2.150000X2.150000*%",
            "%ADD38C,6.200000*%",
        ]
        for p in PADS:
            s = p["size"]
            sh = p["shape"]
            ap = "D34"
            if s <= 1.65:
                ap = "D31" if sh == "rect" else "D30"
            elif s <= 1.75:
                ap = "D33" if sh == "rect" else "D32"
            elif s <= 1.85:
                ap = "D35" if sh == "rect" else "D34"
            elif s <= 2.1:
                ap = "D37" if sh == "rect" else "D36"
            elif s >= 5.0:
                ap = "D38"
            mask_lines.append(f"{ap}*")
            mask_lines.append(f"X{to_gerber_coord(p['x'])}Y{to_gerber_coord(p['y'])}D03*")
        mask_lines.append("M02*")
        with open(os.path.join(gerber_dir, f"defro_k1p4_interface-{('F_Mask.' if mask_ext == 'gts' else 'B_Mask.') + mask_ext}"), "w") as f:
            f.write("\n".join(mask_lines))

    # 6. Silkscreen Top (.gto)
    silk_lines = [
        "G04 Silkscreen Top*",
        "%FSLAX46Y46*%",
        "%MOMM*%",
        "%LPD*%",
        "%ADD10C,0.150000*%",
        "D10*",
    ]
    # Draw component frames
    rects = [
        (2.0, 14.5, 13.0, 35.5),
        (21.0, 4.5, 37.0, 16.5),
        (20.5, 22.5, 34.5, 38.0),
        (40.0, 18.5, 67.0, 40.0)
    ]
    for x1, y1, x2, y2 in rects:
        silk_lines.append(f"X{to_gerber_coord(x1)}Y{to_gerber_coord(y1)}D02*")
        silk_lines.append(f"X{to_gerber_coord(x2)}Y{to_gerber_coord(y1)}D01*")
        silk_lines.append(f"X{to_gerber_coord(x2)}Y{to_gerber_coord(y2)}D01*")
        silk_lines.append(f"X{to_gerber_coord(x1)}Y{to_gerber_coord(y2)}D01*")
        silk_lines.append(f"X{to_gerber_coord(x1)}Y{to_gerber_coord(y1)}D01*")
    silk_lines.append("M02*")
    with open(os.path.join(gerber_dir, "defro_k1p4_interface-F_SilkS.gto"), "w") as f:
        f.write("\n".join(silk_lines))

    # 7. Zip Gerbers for JLCPCB / PCBWay
    zip_path = os.path.join(PCB_DIR, "defro_k1p4_gerbers_jlcpcb.zip")
    with zipfile.ZipFile(zip_path, "w", zipfile.ZIP_DEFLATED) as zipf:
        for f in os.listdir(gerber_dir):
            zipf.write(os.path.join(gerber_dir, f), arcname=f)
    print(f"[+] Gerber ZIP package generated: {zip_path}")

generate_gerbers()

def generate_svg_renders():
    # 1. Top View SVG
    scale = 14 # 1mm = 14px -> 70mm = 980px, 50mm = 700px
    svg_w = int(BOARD_W * scale)
    svg_h = int(BOARD_H * scale)

    svg_top = [
        f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {svg_w} {svg_h}" width="{svg_w}" height="{svg_h}" style="background-color:#161b22; font-family:system-ui,sans-serif;">',
        '  <defs>',
        '    <filter id="shadow" x="-5%" y="-5%" width="110%" height="110%"><feDropShadow dx="2" dy="4" stdDeviation="4" flood-color="#000" flood-opacity="0.6"/></filter>',
        '  </defs>',
        f'  <g transform="scale({scale})">',
        # PCB Solder Mask Body
        f'    <rect x="0" y="0" width="{BOARD_W}" height="{BOARD_H}" rx="{CORNER_R}" fill="#0e5335" stroke="#1d8355" stroke-width="0.3" filter="url(#shadow)"/>',
        # Silkscreen text
        '    <text x="35.0" y="3.5" font-size="1.5" fill="#f0f6fc" font-weight="bold" text-anchor="middle">DEFRO K1P4 WiFi RS-UART v1.0</text>',
        '    <text x="35.0" y="48.5" font-size="1.1" fill="#c9d1d9" text-anchor="middle">ESP8266 WEMOS D1 MINI &bull; TECH STEROWNIKI</text>',
        '    <text x="7.5" y="13.0" font-size="1.2" fill="#e6edf3" font-weight="bold">RJ12</text>',
        '    <text x="16.0" y="6.0" font-size="0.9" fill="#8b949e" text-anchor="middle">JP1:PWR</text>',
        '    <text x="16.0" y="16.0" font-size="0.9" fill="#8b949e" text-anchor="middle">JP2:RX</text>',
        '    <text x="16.0" y="26.0" font-size="0.9" fill="#8b949e" text-anchor="middle">JP3:TX</text>',
        '    <text x="16.0" y="36.0" font-size="0.9" fill="#8b949e" text-anchor="middle">JP4:GND</text>',
        '    <text x="29.0" y="3.8" font-size="1.1" fill="#58a6ff" text-anchor="middle">MINI-360 DC-DC</text>',
        '    <text x="27.5" y="21.5" font-size="1.0" fill="#7ee787" text-anchor="middle">LEVEL SHIFTER 4CH</text>',
        '    <text x="53.4" y="17.5" font-size="1.3" fill="#ffa657" font-weight="bold" text-anchor="middle">WEMOS D1 MINI</text>',
        '    <text x="51.8" y="48.0" font-size="0.9" fill="#8b949e" text-anchor="middle">I2C / AUX</text>',
        # Silkscreen component boxes
        '    <rect x="2.0" y="14.5" width="11.0" height="21.0" rx="0.5" fill="none" stroke="#f0f6fc" stroke-width="0.2"/>',
        '    <rect x="21.0" y="4.5" width="16.0" height="12.0" rx="0.5" fill="none" stroke="#58a6ff" stroke-width="0.2" stroke-dasharray="0.8,0.4"/>',
        '    <rect x="20.5" y="22.5" width="14.0" height="15.5" rx="0.5" fill="none" stroke="#7ee787" stroke-width="0.2" stroke-dasharray="0.8,0.4"/>',
        '    <rect x="40.0" y="18.5" width="27.0" height="21.5" rx="0.5" fill="none" stroke="#ffa657" stroke-width="0.2" stroke-dasharray="0.8,0.4"/>',
    ]

    # Render Top Copper Tracks
    for t in TRACKS:
        if t["layer"] == "F.Cu":
            pts = t["pts"]
            w = t["w"]
            color = "#e3b341" if "5V" in t["net"] or "12V" in t["net"] else "#388bfd"
            d_path = f"M {pts[0][0]} {pts[0][1]}"
            for pt in pts[1:]:
                d_path += f" L {pt[0]} {pt[1]}"
            svg_top.append(f'    <path d="{d_path}" fill="none" stroke="{color}" stroke-width="{w}" stroke-linecap="round" stroke-linejoin="round"/>')

    # Render Pads
    for p in PADS:
        x = p["x"]
        y = p["y"]
        s = p["size"]
        d = p["drill"]
        sh = p["shape"]
        color = "#f0883e" if "H" in p["id"] else "#f1e05a"
        if sh == "rect":
            svg_top.append(f'    <rect x="{x - s/2}" y="{y - s/2}" width="{s}" height="{s}" rx="0.1" fill="{color}" stroke="#b08800" stroke-width="0.08"/>')
        else:
            svg_top.append(f'    <circle cx="{x}" cy="{y}" r="{s/2}" fill="{color}" stroke="#b08800" stroke-width="0.08"/>')
        # Drill hole
        svg_top.append(f'    <circle cx="{x}" cy="{y}" r="{d/2}" fill="#161b22"/>')

    svg_top.append('  </g>')
    svg_top.append('</svg>')

    top_svg_path = os.path.join(PCB_DIR, "board_render_top.svg")
    with open(top_svg_path, "w", encoding="utf-8") as f:
        f.write("\n".join(svg_top))
    print(f"[+] Top View SVG rendered: {top_svg_path}")

generate_svg_renders()
