"""Gas leak monitor board for its own copy of the indoor case. x and y are the case's own (as in case.part.txt).

It replaces the wiring, the loose parts and the buzzer board. The step-up board (MT3608) and the gas sensor stay
separate and are joined by wires. No mains voltage: the charger is a bought USB one."""
from boardkit import Board, run
b = Board("gas_leak_monitor", "Gas leak monitor board",
          # Notches for the leads from the battery and for the post of the turning bar
          outline=[(-32, 44.2), (-25.2, 44.2), (-25.2, 41.7, .5), (-17.2, 41.7), (-17.2, 51.1), (-5.8, 51.1), (-5.8, 41.7),
                   (32, 41.7), (32, 69.6), (-32, 69.6)],
          radius=0.6, holes=[(29.6, 43.9, 2.2), (-21.0, 43.9, 2.2), (-20.6, 57.4, 2.2)],
          texts=[("I+", 17.4, 45.25, {"size": 0.8}), ("I-", 19.94, 45.25, {"size": 0.8}), ("O-", 22.48, 45.25, {"size": 0.8}), ("O+", 25.02, 45.25, {"size": 0.8})],
          notes=["Pins as in gas_leak_monitor.ino: D0 gas sensor, D6 buzzer (LOW = on), D7 test button to GND.",
                 "D0 has no pull-up on purpose. The LoRa board's 10 k on D0 is not connected."])
b.core(xiao=(4.2, 57.0), wio=(22.8, 57.0), rot=0, d0="GAS", d6="BUZZER", d7="BUTTON")
b.battery(plug=(-29.2, 48.0), fet=(19.4, 64.2), res=(24.2, 64.2))
b.radio_caps(c10u=(18.6, 60.4), c100n=(26.6, 60.4))
B = "5 V for the heater: charger or battery, whichever is higher"
b.add("D2", "Diode:1N5819", "Diode_SMD:D_SMA", "SS14", {1: "HEATER_IN_PWR", 2: "+5V"}, (22.8, 56.8), 180, "SS14", "Schottky diode 40 V 1 A, SMA (1N5819 type)", B)
b.add("D3", "Diode:1N5819", "Diode_SMD:D_SMA", "SS14", {1: "HEATER_IN_PWR", 2: "BAT+"}, (22.8, 52.9), 180, "SS14", "Schottky diode 40 V 1 A, SMA (1N5819 type)", B)
b.add("F1", "Device:Polyfuse", "Fuse:Fuse_1812_4532Metric", "750mA", {1: "HEATER_IN_PWR", 2: "BOOST_IN_PWR"}, (22.8, 48.8), 0, "1812 PTC, 0.75 A hold, 13 V or more", "Resettable fuse 0.75 A hold, 1812", B)
b.res("R2", "1k", {1: "+5V", 2: "GND"}, (22.6, 60.4), 0, block=B)
b.wires("J2", 4, "BOOST 5.0V", {1: "BOOST_IN_PWR", 2: "GND", 3: "GND", 4: "HEATER_PWR"}, (17.4, 43.2), 90, None, B)
B = "Gas sensor (MQ-6)"
b.jst("J3", "XH", 4, "SENSOR", {1: "HEATER_PWR", 2: "GND", 3: "+3V3", 4: "GAS"}, (-28.1, 65.4), 0, {1: "H", 2: "H", 3: "A", 4: "B"}, B)
b.res("R3", "10k", {1: "GAS", 2: "GND"}, (1.7, 64.6), 0, block=B)
b.cap("C3", "100nF", {1: "GAS", 2: "GND"}, (1.7, 62.3), 0, block=B)
B = "Test button"
b.jst("J4", "XH", 2, "BUTTON", {1: "BUTTON", 2: "GND"}, (-28.6, 56.0), 0, None, B)
B = "Buzzer"
b.pnp_switch(4, "BUZZER", "BUZZ+", q=(7.2, 60.0), rb=(1.9, 51.0), rp=(7.2, 56.6), q_rot=180, rp_rot=180, block=B)
b.add("BZ1", "Device:Buzzer", "Buzzer_Beeper:Buzzer_12x9.5RM7.6", "3V active", {1: "BUZZ+", 2: "GND"}, (-15.2, 60.0), 0, "Active 3 V, 12 x 9.5 mm, pins 7.6 mm", "Active buzzer 3 V, 12 mm, at most 30 mA", B, {1: "+"})
b.add("D1", "Diode:1N4148W", "Diode_SMD:D_SOD-123", "1N4148W", {1: "BUZZ+", 2: "GND"}, (-20.4, 52.4), 90, "1N4148W", "Diode, SOD-123, takes the buzzer coil's kick", B)
run(b)
