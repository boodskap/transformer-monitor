"""Transformer monitor board for the shared solar case. x and y are the case's own (middle of the base = 0, 0)."""
from boardkit import Board, run
# The whole tray, but for the corner where the cable's wires come up
b = Board("transformer_monitor", "Transformer monitor board", version="0.1", date="2026-12-26",
          outline=[(-33, -20, 4.5), (34, -20, 4.5), (34, 20, 4.5), (-17.9, 20), (-17.9, 9.8, 0), (-33, 9.8)],
          notes=["Pins as in transformer_monitor.ino: D0 probe, D6 SDA, D7 SCL. ADS1115 at 0x48: A0 to A2 clamps, A3 half supply.",
                 "Clamps: only types with a built-in resistor that give 0.333 V. Never one with a 1 A, 5 A or mA output.",
                 "R7 to R9 pull an input to GND when a clamp's wire breaks, so that the fault is seen."])
# The radio boards' pins keep clear of the tray's steel screw heads at (31, 15.5) and (31, -15.5): don't move them outward
b.core(xiao=(20.3, 9.6), wio=(20.3, -9.0), rot=-90, d0="PROBE", d6="SDA", d7="SCL")
b.battery(plug=(-15.3, 14.0), fet=(13.9, 10.4), res=(14.1, 6.4))
b.solar(panel=(-7.8, 13.9), switch=(0.6, 13.9), zener=(16.7, -6.4), schottky=(20.3, -6.4), zener_rot=90, schottky_rot=90)
b.radio_caps(c10u=(28.5, -6.0), c100n=(24.6, -9.2), rot10=90)

W = "Cable to the clamps and the probe"
# Eight pins, so that it can't be mixed up with any other plug
b.jst("J4", "XH", 8, "CLAMPS + PROBE", {1: "L1_OUT", 2: "MID", 3: "L2_OUT", 4: "MID", 5: "L3_OUT", 6: "PROBE_V", 7: "PROBE_OUT", 8: "GND"}, (-29.6, 4.6), 0,
      {1: "1", 2: "C", 3: "2", 4: "C", 5: "3", 6: "V", 7: "S", 8: "G"}, W)
# Right at the plug, before any resistor: take static and the spikes that lightning far away puts on the cable
def guard(ref, a, c, at):
    b.add(ref, "Power_Protection:USBLC6-2SC6", "Package_TO_SOT_SMD:SOT-23-6", "USBLC6-2SC6", {1: a, 2: "GND", 3: c, 4: c, 5: None, 6: a}, at, 270,
          "USBLC6-2SC6", "Protection against static and surges for two wires, SOT-23-6", W)
guard("U4", "L1_OUT", "L2_OUT", (-26.6, -4.6))
guard("U5", "MID", "L3_OUT", (-20.4, -4.4))
guard("U6", "PROBE_V", "PROBE_OUT", (-14.2, -4.4))

B = "Half supply for the clamps"
b.res("R2", "100k", {1: "+3V3", 2: "MID"}, (-3.6, 7.6), 0, block=B)
b.res("R3", "100k", {1: "MID", 2: "GND"}, (-3.6, 4.9), 0, block=B)
b.cap("C3", "10uF", {1: "MID", 2: "GND"}, (-3.6, 2.2), 0, kind="X5R 10 V", block=B)

B = "Clamps to the converter"
for n, x in ((1, -22.6), (2, -17.0), (3, -11.4)):
    b.res(f"R{n + 3}", "1k", {1: f"L{n}_OUT", 2: f"A{n - 1}"}, (x, -9.0), 0, block=B)
    b.res(f"R{n + 6}", "1M", {1: f"L{n}_OUT", 2: "GND"}, (x, -12.2), 0, block=B)
b.add("U3", "Connector_Generic:Conn_01x10", "Connector_PinHeader_2.54mm:PinHeader_1x10_P2.54mm_Vertical", "ADS1115 BOARD",
      {1: "+3V3", 2: "GND", 3: "SCL", 4: "SDA", 5: "GND", 6: None, 7: "A0", 8: "A1", 9: "A2", 10: "MID"}, (-29.26, -17.8), 90,
      "ADS1115 board, 28 x 18 mm, 1x10 pins", "Bought ADS1115 board on its own pins, parts up, lying toward the plug", B, {1: "V", 10: "A3"})

B = "Temperature probe DS18B20"
b.res("R10", "100", {1: "+3V3", 2: "PROBE_V"}, (4.6, 7.6), 0, "1206", B)
b.res("R11", "4.7k", {1: "+3V3", 2: "PROBE"}, (4.6, 4.6), 0, block=B)
b.res("R12", "100", {1: "PROBE", 2: "PROBE_OUT"}, (4.6, 1.8), 0, block=B)
b.cap("C4", "100nF", {1: "PROBE_V", 2: "GND"}, (4.6, -1.0), 0, "0805", "X7R 16 V", B)
b.cap("C5", "100nF", {1: "+3V3", 2: "GND"}, (-29.4, -13.4), 0, "0805", "X7R 16 V", "Clamps to the converter")
run(b)
