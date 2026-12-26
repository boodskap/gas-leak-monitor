# Gas Leak Monitor

A box for low on the kitchen wall that beeps when its sensor reacts to cooking gas (LPG), and reports it by radio. You can print and build it yourself, to learn from or to develop further. It runs from a USB phone charger, and a battery takes over in a power cut.

> [!CAUTION]
> **This is an uncertified proof of concept. It must not replace a certified gas alarm.** Nobody has tested it with gas. Do not rely on it to protect anybody.
>
> - **It is not explosion-proof.** Its sensor is heated, and it has a battery and a charger. In a dangerous mix of gas and air, the unit itself could be what ignites it.
> - **Never test it with real gas**, and that includes a lighter or a stove knob. That belongs in a laboratory that is equipped for it. There is a [harmless check of the electronics](#checking-it-without-gas) below.
> - **Do not use print files from before 25 December 2026, 23:30 India time.** Their battery pack or their wall screws were too weak, and the circuit board does not fit. The case of this version is 111 mm long, the older ones 101 mm. Print all five parts from this version, and do not mix them with older ones.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes.
>
> **This product works with mains power or safety. Have a qualified person check it before use, and don't rely on it as your only protection.**

| Closed | Battery pack tipped out |
|---|---|
| ![The closed monitor: raised vents over the sensor, a red test button, the letters LPG, and the bar over the battery pack](docs/images/closed.png) | ![The bar turned aside and the battery pack tipped out of the case](docs/images/pack_out.png) |

The case is 85 × 111 × 24 mm, and 33 mm at the vents. A turning bar holds the battery pack in. The charger's cable, which leaves the top, is not drawn.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

## If it sounds, or if you smell gas

Behave as if the gas were real, also when you think that it is a false alarm. This is the advice that is commonly given in India:

1. Do not touch any switch, on or off. Leave plugs in their sockets, **this unit's charger too**. No flame, no lighter, no exhaust fan.
2. Turn off the stove and the cylinder's regulator, if you can do it without danger. Open doors and windows.
3. Get everybody out, and call from outside: 1906 is published as the LPG leak helpline, and 112 is the emergency number. Check your gas company's own advice and number before you need them.

## What it does

- **Beeps by itself** within about ten seconds of its sensor passing the alarm level, with or without the receiver. The alarm also runs while the radio is busy.
- **Reports it** to the [LoRa Receiver](https://github.com/boodskap/lora-receiver), which can pass it on to [Boodskap](https://boodskap.io), an IoT platform. It can also report to a LoRaWAN gateway instead.
- **Watches its own sensor.** A missing, cold or much weakened sensor makes it chirp and report `sensor_fault`.
- **Goes on in a power cut**, for about four hours by calculation. It beeps when the power goes and chirps when its battery gets low.
- **Has a button** that tests the sound and the radio, and silences an alarm for five minutes.

## What it can't do

- **Measure.** The percentage that it shows is a rough estimate from the sensor's data sheet. No unit has been calibrated with gas.
- **Tell gases apart.** Alcohol, sprays, perfume, cleaning liquids, smoke and strong cooking fumes can also set it off. Expect false alarms.
- **Notice piped natural gas (PNG)** well. That is methane. It rises, and this sensor is not made for it. It does not notice carbon monoxide either.
- **Notice gas that does not reach it.** One unit covers one room at best, and a draught can carry gas away from it.
- **Warn in its first three minutes** after it was switched on, or started again. The sensor has to get hot first.
- **Shut off the gas.**
- **Wake everybody.** Its beeper is small, and we have not measured how loud it is.

## How it fits together

![Cutaway of the gas leak monitor on a wall, low above the floor: the gas sensor in its vented chamber, the boards beside it, and the battery pack below](docs/images/cutaway.png)

![Exploded view of the gas leak monitor with every larger part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. Small details on the bought boards are simplified. The antenna, wires, diodes, fuse, resistors, capacitor, spring contacts and screws are not drawn.

## Parts and cost

About **₹2,570** before delivery, if you have a spare phone charger and cable. Prices were on Indian shops' pages in December 2026, and those marked "est." are our estimates. The home receiver is separate and costs about ₹3,100. One receiver serves all your sensors.

| Part | About ₹ |
|---|---|
| Seeed XIAO nRF52840 with Wio-SX1262 radio and antenna, sold as a kit ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1,519 |
| MQ-6 gas sensor by Winsen, **the bare sensor and not the one on a board** ([Evelta](https://evelta.com/lpg-propane-gas-sensor-mq-6)) | 105 |
| MT3608 step-up board, adjustable ([Robocraze](https://robocraze.com/products/mt3608-dc-dc-boost-module-2v-24v)) | 35 |
| Active buzzer board, 3.3 to 5 V ([Robocraze](https://robocraze.com/products/active-buzzer-module)) | 25 |
| Push button PBS-110, normally open, 7 mm thread ([FlyRobo](https://www.flyrobo.in/pbs-110-push-button-switch-press-through-green)) | 29 |
| LiPo cell 103450, 3.7 V 1800 mAh, with protection board, at most 50.5 mm long over everything ([Probots](https://probots.co.in/3-7v-1800mah-lipo-battery-103450-open-ended.html)) | 339 |
| TP4056 charger board, USB-C, with protection: B+, B−, OUT+ and OUT− pads ([Robocraze](https://robocraze.com/products/tp4056-battery-charger-c-type-module-with-protection-1)). Or our own [board with a temperature sensor](https://github.com/boodskap/lora-receiver/tree/main/hardware/battery-pack-pcb), which stops charging when the cell is too hot or cold. Nobody has made or tested that one yet | 18 |
| Magnetic spring contact pair, 2-pin ([Probots](https://probots.co.in/2p-magnetic-spring-loaded-pogo-pin-male-female-connector-socket-2-54-mm-pitch-dip.html)) | 149 |
| 2 Schottky diodes 1N5819 ([Robocraze](https://robocraze.com/products/1n5819-diode-pack-of-5), pack of 5) | 9 |
| Resettable fuse, 750 mA hold current | 10 (est.) |
| Resistors 1 kΩ and 10 kΩ, ¼ W, and a 100 nF ceramic capacitor | 10 (est.) |
| M2.5 × 8 mm screws: 3 pan head, 4 countersunk. One M3 × 16 mm pan head for the bar | 35 (est.) |
| For the wall: 2 pan head screws of 4 mm, 2 countersunk screws of 3.5 mm, and plugs | 20 (est.) |
| About 90 g of ASA or PETG filament | 95 (est.) |
| Wire, heat-shrink tube, foam, mounting and polyimide (Kapton) tape, small cable tie, epoxy | 170 (est.) |
| USB phone charger with a BIS mark, 5 V and at least 1 A, and a USB-C cable with a straight plug | have one, or 250 (est.) |

> **The battery cell's length:** ask the shop for it or measure it before you buy several: many are 51 to 54 mm and do not fit. Never press, bend or fold a cell to make it fit. If yours is longer, take type 103048 (48 x 30 x 10 mm, about 1500 mAh) or 103040 (40 x 30 x 10 mm, 1200 mAh), also with a protection board. The battery then lasts about a sixth or a third less.

## Printing

> [!TIP]
> Measure the gas sensor, the spring contacts, the boards and the battery cell before you print. Their sellers do not state every size. If yours differ, change `sensor_d`, `contact_l`, `contact_w` and `cable_d` in [`case.part.txt`](hardware/source/case.part.txt) and `board_l` in [`pack.part.txt`](hardware/source/pack.part.txt). The sensor was taken as 18 mm across and 17 mm high without its pins. The pack is made for a cell of 50 × 34 × 10 mm and leaves about 2 mm above it, because these cells vary and swell a little with age. Do not press in a larger one.

ASA is the better choice for this one, because the sensor is always warm. PETG also works for a trial. Do not use PLA. Print with 4 walls and 0.2 mm layers. Nothing needs supports, and the files already lie the right way up. The roof of the vents bridges 23 mm.

| File in [`hardware/stl`](hardware/stl) | Copies |
|---|---|
| `case.stl`, `lid.stl` | 1 each |
| `pack_shell.stl`, `pack_cover.stl` | 1 each |
| `pack_lock.stl`, the turning bar, 60 % infill | 1 |

[`gas_leak_monitor_plate.3mf`](hardware/gas_leak_monitor_plate.3mf) holds all five together, set to PETG, and [`gas_leak_monitor.step`](hardware/gas_leak_monitor.step) is for changing them in a CAD program. The pack is the same as in our other indoor sensors. **Print one pack first and try its latch in the case**, before you print more than one set.

### Strength

Simulated in PETG at 40 °C, with a target factor of 2:

| Load | Weakest part | Factor |
|---|---|---|
| 2 kg pull at the pack, bar closed | case / bar | 2.6 / 4.2 |
| 2 kg pull at the lid | lid | 8.3 |
| 2 kg pull at the pack's latch, bar open | case | 3.2 |
| 2 kg pull at the pack's tabs, bar open | case | 2.1 |

These are computer estimates of one part at a time, not a test. They leave out the screws, the wall, falls, wear and hotter places. A poor print can break at these loads.

## Wiring

![Wiring diagram with every part named](docs/images/wiring.png)

Also as a [PDF to print](docs/wiring_diagram.pdf).

| From | To |
|---|---|
| Battery pack +, − | XIAO BAT+, BAT− pads |
| Phone charger's cable | XIAO's own USB-C socket |
| 1 kΩ resistor | Between the XIAO's 5V and GND |
| XIAO 5V, and battery pack + | Each through its own 1N5819, stripe away from it, to the 750 mA fuse |
| Fuse, GND | Step-up board VIN+, VIN− |
| Step-up board VOUT+, VOUT− (5.0 V) | The sensor's two H pins, either way round |
| Sensor, both A pins | 3V3 |
| Sensor, both B pins | D0, **on the XIAO itself, after its pin was [cut](#first-cut-the-d0-pin)** |
| 10 kΩ resistor and 100 nF capacitor, side by side | Between that D0 wire and GND |
| Buzzer board VCC, GND, I/O | 3V3, GND, D6 |
| Test button | D7 and GND |

### First: cut the D0 pin

**Without this cut the monitor cannot notice a leak.** The radio board has a 10 kΩ resistor of its own from D0 to 3V3. If the XIAO's D0 pin plugs into it, that resistor sits beside the gas sensor and hides most of what the sensor does. Do this **before you join the two boards**:

1. Find D0: with the USB socket at the top, it is the first pin on the left. Cut that one pin flush with its black strip, so that it cannot enter the radio board. If the pin strip is not soldered yet, pull that pin out of it instead.
2. Solder the wire for the sensor to D0 on the XIAO itself, and solder the battery leads to the BAT pads underneath.
3. Join the boards. With no battery, no USB and nothing else on the D0 wire, measure between D0 and 3V3 with a meter. **It must not show about 10 kΩ.** If it does, the pin still touches: take the boards apart and cut it shorter.
4. Only then connect the sensor, the 10 kΩ resistor and the capacitor to the D0 wire.

The program refuses to learn clean air from a unit without the cut, and reports `sensor_fault`. That is a second net and does not replace the meter.

### Why it is wired this way

The two diodes pass on whichever voltage is higher. So the charger feeds the heater while it can, and the battery takes over at once when it can't. The 1 kΩ resistor drains an idle charger, so that a power cut is noticed quickly.

The radio board uses D1 to D5 and D8 to D10, so leave those free. The BAT pads are under the XIAO: solder that lead before the radio board covers them.

## Circuit board

The pictures of the board are [at the top of this page](#gas-leak-monitor).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. Hand wiring stays the other way to build it.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/gas_leak_monitor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**What stays outside the board:** the gas sensor, the test button, the battery pack, and the MT3608 step-up board, which stays a bought one. No buzzer board is needed.

**What is different:** with this board, you do **not** cut the D0 pin, because the board does not join D0 to the radio board. Never plug the radio board straight onto the XIAO when you use it here: that brings the fault back. The board also has a transistor that keeps a battery with swapped wires away from the XIAO, and its own buzzer with a transistor to drive it.

### Ordering it

Everything is in [`hardware/pcb`](hardware/pcb): the KiCad 9 project, a STEP model, and in [`fabrication`](hardware/pcb/fabrication) the Gerber files for the board maker, the parts list, the placement list, the [schematic](hardware/pcb/fabrication/gas_leak_monitor_schematic.pdf) and the [assembly drawing](hardware/pcb/fabrication/gas_leak_monitor_assembly_drawing.pdf). Order 2 layers, 1.6 mm thick, with a lead-free finish. The board maker can fit the small flat parts. Shop part numbers are left empty, so fill them in, and compare each part's direction with the maker's preview.

These sizes are not confirmed. Check them before you order:

- the height of the radio board's sockets (8.5 mm assumed) and the thickness of both boards (1.2 mm)
- the buzzer's pins (7.6 mm apart) and the pin order of your SS8550 transistor (1 base, 2 emitter, 3 collector expected)

### Which plug is which

| On the board | Plug | Goes to |
|---|---|---|
| BATTERY | JST PH, 2 pins | The contacts in the case's tower, plus to + |
| SENSOR | JST XH, 4 pins | H and H to the sensor's two H pins, A to both A pins, B to both B pins |
| BUTTON | JST XH, 2 pins | Test button, either way round |
| BOOST 5.0V | 4 holes for wires | Step-up board: I+ to VIN+, I− to VIN−, O− to VOUT−, O+ to VOUT+ |

### Assembling it

1. Solder the small parts, or have the board maker do it. Then solder the buzzer with its plus at the + sign, and the sockets. The fuse F1 is missing in the pictures, but it must be fitted.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with these wires through the two inner holes. Check that they touch neither each other nor another pad, solder the 14 pins and then the two wires, and cut them short.
3. Solder two rows of 7 pins for the radio board. Plug it on **face down, with its own button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Solder the four wires to the step-up board. Leave the sensor and the battery unplugged.
5. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
6. Power it from USB only, and turn the step-up board's screw until O+ and O− show **5.0 V**. Only then may the sensor be plugged in. Load the program, and do the [check without gas](#checking-it-without-gas) with its resistors between A and B of the SENSOR plug.
7. Pull out the USB cable, check the battery's polarity with a meter, and plug it in.
8. Screw the board onto the case's three posts with **M2 × 5 mm** screws. Longer ones come through the back.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **Fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0**.
3. Open `firmware/gas_leak_monitor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

It beeps once when it starts. If it beeps all the time instead, your buzzer board works the other way round: change `BUZZER_ON` in `config.h` to `HIGH`.

## Checking it without gas

Do this on the table, **before** you connect the gas sensor. On the circuit board, 3V3 and D0 are A and B of the SENSOR plug. Two resistors take its place, so there is no gas and nothing hot. It tests the electronics, the program and the radio. It does **not** show that the sensor notices gas.

Do not skip it: a unit that fails any step must not be used.

1. Power the step-up board and turn its small screw until a meter shows 5.0 V between VOUT+ and VOUT−. It can take many turns. More than 5.1 V can damage the sensor.
2. Put a 47 kΩ resistor between 3V3 and D0. It stands for clean air. Plug in the charger and wait 15 minutes. It chirps now and then, because it does not know clean air yet.
3. Hold the button for 10 seconds until you hear two short beeps. Now it takes the 47 kΩ for clean air. **If you hear one long beep and it chirps every minute, stop:** the [D0 pin](#first-cut-the-d0-pin) is probably not cut. On the circuit board, look for a wrong or badly soldered part near the XIAO instead.
4. Put a 10 kΩ resistor beside the 47 kΩ one. After about five seconds the alarm sounds, and the receiver shows `gas_leak`.
5. Press the button briefly. It is quiet, with a chirp every ten seconds. Take the 10 kΩ away, and the alarm is over after a minute.
6. Take the 47 kΩ away too. After half a minute the receiver shows `sensor_fault`, and it chirps every minute.
7. Pull out the charger, with the battery connected. It beeps twice, and the receiver shows that `mains_on` is off.

## Putting it together

![Inside of the case: the gas sensor in its own chamber at the upper left, the step-up board at the upper right, the cable slot in the middle of the top wall, buzzer and radio below, and a wall screw hole in each upper corner](docs/images/inside.png)

> [!WARNING]
> **Keep silicone away from the sensor:** no silicone glue, sealant or spray, now or later in the same room. Winsen says of its sensors of this kind that silicone vapour makes them insensitive for good. Such damage gives no smell or sign, and this unit notices it only when it is severe.

The picture shows the hand-wired version. The circuit board takes the place of the buzzer board and the radio, and the step-up board stays where it is.

1. Let the printed parts air for a few days. Then hold the empty case where it will hang, mark all four screw holes on the wall, and drill them. That is easier now than with the electronics inside. See [where to put it](#where-to-put-it).
2. Glue the spring half of the contacts into the case's tower, with its wires led out through the opening.
3. Wire the pack: cell red to B+, black to B−, OUT+ and OUT− to the flat half of the contacts. Keep the cell's bare wires apart all the time, and do not solder onto the cell itself.
4. **Before you glue the pack's contacts, check with a meter that plus meets plus, and that the magnets attract.** Let this half find its place on the other one, and then glue it. Screw on the pack's cover, and charge the pack through its own USB-C socket until its light shows that it is full.
5. Solder wires to the gas sensor's pins and insulate each one. Lead them through the collar and out under the chamber's wall, and stand the sensor in the collar with its metal net up. If it is loose, put a turn of polyimide tape round its base. The lid's vents keep it from falling out.
6. With hand wiring, check once more that the [D0 pin is cut](#first-cut-the-d0-pin) and that the meter showed it. Stick in the step-up board, the buzzer under its slots, and the radio with its USB socket toward the cable slot. With the circuit board, stick in only the step-up board and screw the circuit board onto its posts. Keep the antenna flat along the outer wall, away from the battery and outside the sensor's chamber.
7. Plug the cable into the XIAO, lay it into the slot, and put a cable tie round it just inside the wall, so that it cannot be pulled out. Fit the button into the lid and screw the lid on. Screw the bar onto the lid with the M3 screw, just tight enough that it still turns by hand but not by itself.
8. Turn the bar to the right, off the pack. Put the pack's two tabs into the slots, and press the other end down until it clicks. **Turn the bar back over the pack.** Pull at the pack with about 2 kg: nothing may crack or come loose.

### Teaching it clean air

A new sensor has to stay hot for **at least 48 hours** before its readings settle, and for a week if it lay in a drawer for more than half a year. Until it has learnt clean air it reports `sensor_fault`, chirps every ten minutes, and **does not warn properly**.

1. Leave it plugged in for that time, in the room where it will hang.
2. Air the room well for half an hour. Make sure that there is no gas, no cooking, and nothing with alcohol about. If it learns in air that has gas in it, it will miss leaks later.
3. Hold the button for 10 seconds. Two short beeps mean that it has learnt. One long beep means that the reading was not steady for the last ten minutes, or not believable: air again and try later. If it also chirps every minute, check the [D0 pin](#first-cut-the-d0-pin) of a hand-wired unit. A sensor with less than 13 kΩ in clean air is refused too, because the program cannot tell it from a pin that was not cut. Use another sensor then.

Teach it again every few months, and after you change the sensor.

### Where to put it

LPG is heavier than air and collects near the floor. Makers of bought LPG alarms commonly ask for **15 to 30 cm above the floor**, in the same room as the cylinder and the stove.

- Keep it at least 1.5 m from the cylinder. **Never put it in the cupboard with the cylinder**, where gas would be thickest: it is not explosion-proof.
- Not behind a door or a curtain, next to a fan, or where the floor is washed with much water. Splashes spoil the sensor.
- Hang it upright, with the vents above the battery pack, so that the sensor's heat rises away from the battery. **Use all four screws:** two pan head screws of 4 mm behind the pack, with heads no higher than 3 mm, and two countersunk ones of 3.5 mm in the upper corners. The upper two are under the lid, so take the lid off for them, unplug the charger and take the pack out first, and use a slim screwdriver beside the gas sensor.
- At this height, children and pets can reach the button, the pack and the cable. Fix the cable to the wall.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) and open its web page. The monitor has its own card there.
2. Open the card's settings to give it a name and to change its settings.

It reports every ten minutes, at once when something changes, and every two minutes while there is gas:

| Name | Meaning |
|---|---|
| `gas_leak` | the alarm is on |
| `sensor_fault` | the sensor is missing, cold, much weaker than before, or has not learnt clean air. Also when it reads too low for clean air for ten minutes without an alarm, as it does if the D0 pin was not cut |
| `gas_lel_percent` | a rough, cautious estimate of the gas, as a share of the level that can explode. Left out while the sensor warms up, has a fault or has not learnt |
| `mains_on` | whether the charger gives power |
| `battery_mv`, `battery_low`, `charging` | its battery |

### Settings

| Name | First value | Meaning |
|---|---|---|
| `period_s` | 600 | Time between reports |
| `high_gas_percent` | 10 | Alarm level, 1 to 50. Lower warns earlier, with more false alarms |

There is no setting that turns the sound off. Change these on the receiver's web page, over LoRaWAN, or by USB: connect the XIAO to a computer, open the Arduino IDE's Serial Monitor with line ending "New Line", and type `help`. Closing the Serial Monitor starts the monitor again, and then it cannot warn for three minutes.

### What the sounds mean

| Sound | Meaning |
|---|---|
| Long tones, without end | Gas alarm. The same for two seconds after a press of the button is the test |
| A chirp every 10 seconds | Gas alarm that you have silenced. It sounds again after five minutes, or if the reading doubles |
| A chirp every minute | The sensor or its wiring needs checking, the D0 pin first in a new unit |
| Two chirps every minute | The battery is low and there is no power |
| Two long beeps | The power has gone, and the battery has taken over |
| A chirp every ten minutes | It has not learnt clean air yet |

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The firmware is set to India's IN865 band.

1. Over USB, type `show` to see the DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks.
3. To change a setting, send a downlink on port 1, such as `{"high_gas_percent": 8}`. `{"link": "receiver"}` goes back to the home receiver.

A gateway does not say whether it heard a report, and it limits how often a sensor may send. The home receiver is the better choice here.

## How it decides

The heated sensor lets more current through when there is gas. The program compares its resistance with the one that it learnt in clean air.

MQ-6 sensors differ a lot from each other. The data sheet only promises that the resistance falls to a fifth or less in 2000 ppm of propane. The program assumes the weakest sensor that this allows. A usual one reacts more strongly, so it will show too much and warn early. 100 % stands for 1.4 % of gas in air, the lower explosive limit of butane, so the first alarm level of 10 % is meant to be 1400 ppm. How near a real unit comes to that, and how heat, damp and age change it, only a test with real gas in a laboratory can show.

## Battery

The sensor's heater takes up to 0.95 W all the time, so this is not a product for battery alone. In a power cut the pack should last **about four hours** by calculation: about 330 mA from about 1500 usable mAh, less for an ageing cell. This is not measured. When the pack is empty, **the unit goes silent**. It chirps for a while before that.

The XIAO recharges the pack with about 100 mA and gives up after 10 hours, which may not fill an empty one. After a long power cut, charge the pack through its own USB-C socket. It can stay in the case for that. To take it out, turn the bar to the right, press the catch at the pack's end toward the pack, and lift that end. To put it back, tabs in first, then press the other end down until it clicks, and turn the bar over it again. Without the pack, the monitor **dies silently when the power goes**, and it cannot tell that the pack is missing.

> [!WARNING]
> - Charge the pack where you can see it, on a hard surface, at room temperature, and never beside a gas cylinder. Its charger board gets warm, so keep the slots open.
> - The pack stays on a charger all the time. Look at it every few months. If it bulges or its cover no longer sits flat, stop using it.
> - Do not use a swollen, dented or unprotected cell.
> - Do not carry a loose pack with keys or coins. Its contacts are live.
> - Some of these charger boards do not charge from a USB-C to USB-C cable. A USB-A to USB-C cable works.

## More cautions

- **The button does not test the sensor.** It tests the sound and the radio. Between severe faults, a sensor can lose much of its sensitivity without any sign.
- **Sensors wear out.** Write the date on it, and change it after a few years at the latest.
- **News needs power.** In a power cut the receiver, the Wi-Fi router and the internet box usually go off, and then only the beeps tell you.
- **Uploading a new program** has to finish within two minutes, because a watchdog starts the chip again when the alarm program stops. Pressing reset twice avoids that.
- **Privacy.** Readings to the home receiver are signed, so they cannot be forged without your key, but they are not encrypted. LoRaWAN encrypts them.
- **Radio rules.** The home link uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

## Packaging

![The open box from above, with the gas leak monitor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 200 x 135 x 75 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

It is meant as a starting point that a company can take further. A gas alarm is a safety product, so most of that work is testing and approval.

- **Test first, in a gas laboratory:** the response to propane, butane and Indian LPG at several levels; time to alarm; heat, cold and damp; false alarms from alcohol, cooking and cleaning agents; drift over months; what silicone does. Then the backup time, the loudness, the temperature in the sensor's chamber and the radio's range.
- **Change the sensor.** A factory-calibrated module is the biggest step. Figaro's LPM2610, for example, is sold as pre-calibrated and temperature-compensated for home LPG alarms. It needs its own few lines in `gas_watch.h`. A filter against alcohol, and a second sensor to check the first, would help too.
- **Make failure visible:** measure the heater's current, check that the battery is there and healthy, add a light that shows that it works, and count the sensor's life down to a fixed end.
- **Make it louder,** at least as loud as the standard for gas alarms asks, and able to switch a gas valve off.
- **Electronics and case:** one board with its own certified radio module and the 5 V supply on it, a charger made for standby use, encryption on the home link, and a flame-retardant plastic such as UL 94 V-0. Have an expert judge whether it can ignite gas.
- **Look into:** EN 50194-1 (electrical apparatus for detecting combustible gases in homes) and UL 1484 for home gas alarms. For India, ask BIS and a test laboratory which standard applies now: IS 13432 is about LPG leak detectors, but its part on electronic ones appears to be withdrawn. Also WPC equipment type approval for the radio, BIS registration for the cell (IS 16046 Part 2) and the charger, UN 38.3 for shipping the cells, and the rules for battery and electronic waste. Rules change, so ask for the current list.

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/gas_leak_monitor`](firmware/gas_leak_monitor) | The program. `gas_leak_monitor.ino`, `gas_watch.h` and `converter.h` are about gas. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, and the source of the 3D model in `source` |
| [`hardware/pcb`](hardware/pcb) | Circuit board: KiCad 9 project, files for the board maker, parts list, schematic |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib), which has an MIT license too.
