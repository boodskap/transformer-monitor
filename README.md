# Transformer Monitor

A small solar box that you can print and build yourself. It watches a **distribution transformer**, the kind that stands on two poles or on a plinth and feeds a street, a farm or a factory. Three clamps measure the current in the insulated low-voltage cables, and a probe on the outside of the tank follows its temperature. It warns when a phase carries too much, or the tank gets too hot, for a while. It sends by LoRa to a [receiver](https://github.com/boodskap/lora-receiver) or to a LoRaWAN gateway, and the receiver can pass the readings on to [Boodskap](https://boodskap.io), an IoT platform.

> [!CAUTION]
> **A transformer can kill without being touched.** Only the utility's or the owner's authorised electrician may fit, open or remove any part of this, **with the transformer switched off on both sides, tested dead and earthed**. The clamps go round insulated low-voltage cables only. Nothing of it goes near the high-voltage side. Read [Electrical safety](#electrical-safety) first.

> [!NOTE]
> This is an open-source prototype, shared for you to build, learn from and improve. The programs are tested on a computer, and trying them on real boards is the next step. Please review the design for your own needs and use it at your own discretion. If you build one, we'd love to hear how it goes. Companies are welcome to take it further: see [To make this a product](#to-make-this-a-product).
>
> **This product works with mains power or safety. Have a qualified person check it before use, and don't rely on it as your only protection.**

**Who it is for:** electricity distribution companies, and the owners of private transformers: factories, housing societies, hospitals, farms, telecom sites and solar plants. It helps to find overloaded and badly balanced transformers before they fail. **If the transformer belongs to the utility, you need its written permission.** Do not climb up or clamp anything yourself.

> [!WARNING]
> **What it must not be used for**
> - **Protecting the transformer or people.** It switches nothing off, and its reports take minutes and can get lost. It does not replace fuses, breakers, a Buchholz relay, or an oil or winding temperature alarm.
> - **Deciding that something is dead.** 0 A does not mean that a cable is safe to touch.
> - **Billing.** It measures current, not energy, and it is not a certified meter.
> - **Explosive areas.** Never fit it where gas, vapour or dust could form an explosive mix.

## What it does

- **Measures the current of each phase,** so you see the load and how evenly it is shared.
- **Follows the temperature of the tank's outside.** This is not the oil's temperature: see [How it works](#how-it-works).
- **Looks once a minute** and reports every 15 minutes. A warning goes out at once.
- **Waits before it warns,** 10 minutes at first, so that a starting motor does not set it off.
- **Notices a broken clamp or probe wire,** and never sends a made-up reading for it.
- **Runs on sunlight.** A small panel on top charges a 500 mAh battery inside. It takes no power from the transformer.
- **Two ways to send.** The [LoRa Receiver](https://github.com/boodskap/lora-receiver) or a LoRaWAN gateway. You can switch later without opening the case.

```mermaid
flowchart LR
  C[Three clamps on the insulated cables] -- leads --> J[Junction box]
  T[Probe on the tank] -- lead --> J
  J -- 1 m cable --> A[Solar case]
  A -- LoRa --> R[Receiver]
  A -. or LoRaWAN .-> G[Gateway and network server]
  R --> D[Display and web page]
  R -- Wi-Fi --> B[Boodskap]
  G --> B
```

## Contents

[Electrical safety](#electrical-safety) · [How it fits together](#how-it-fits-together) · [How it works](#how-it-works) · [Parts and cost](#parts-and-cost) · [Printing](#printing) · [Wiring](#wiring) · [Circuit board](#circuit-board) · [Loading the firmware](#loading-the-firmware) · [Assembly](#assembly) · [Test it on the table](#test-it-on-the-table) · [Fitting it](#fitting-it) · [Setting it up](#setting-it-up) · [LoRaWAN](#using-a-lorawan-gateway) · [Battery](#battery-life) · [Limits](#limits-and-cautions) · [Packaging](#packaging) · [To make this a product](#to-make-this-a-product)

## Electrical safety

Nothing in this design is joined to the mains. The danger is in reaching the cables, and in what happens when the network has a fault.

- **Authorised people only.** Work under the utility's own rules and permit. Switch off both the high- and the low-voltage side, lock them, test that everything is dead, and earth it. A transformer that is off on one side can be fed from the other, for example by a generator or solar panels in a house.
- **Low-voltage cables only, and only insulated ones,** up to 415 V between phases (433 V at the transformer). Never clamp bare metal, a busbar, an earth lead, or any high-voltage cable, insulated or not.
- **Keep every part on the low-voltage side and below its terminals.** No part, lead or tool may come within the clearances that your utility sets. A lead that comes loose must not be able to swing or be blown to a live terminal.
- **Buy the right clamps.** They must have their load resistor inside and give 0.333 V. Never use one with a 1 A, 5 A or mA output: with its lead open, it can reach a dangerous voltage.
- **Treat the whole unit as if it were live.** The probe touches the earthed tank. In a lightning strike or a high-voltage fault, the tank and the unit can rise to thousands of volts. So **do not open it, plug in USB or touch the junction box while the transformer is on.**
- **No wire may leave the transformer.** Never join the unit to a phone line, a network, a charger or an instrument at the other end of a cable. Radio is its only link.
- **Keep off the pressure relief, the breather, the oil level gauge and the valves.** Never drill or weld on the tank.
- **Do not work on it in rain or when a thunderstorm is near.**

## How it fits together

![Cutaway of the transformer monitor: the solar case on a board, the probe under a steel strip on the tank, the junction box, and three clamps round the insulated cables](docs/images/cutaway.png)

![Exploded view of the transformer monitor with every part named](docs/images/exploded.png)

The pictures are drawn from the 3D model. The distances are much shorter than in reality, and the tank and cables are only hinted at. They show the [circuit board](#circuit-board); a hand-wired unit has the two radio boards stacked and loose resistors instead. Bought parts are simplified. The size of the clamps comes from a seller's drawing that we could not confirm.

![Top and bottom of the circuit board](docs/images/pcb.png)

![The board with the radio boards on it](docs/images/pcb_assembled.png)

## How it works

**Current.** A clamp is a ring that opens. The current in the cable makes a small voltage in it, 0.333 V at the clamp's rated current. A converter board takes 512 samples a second for a tenth of a second for each phase, and the program works out the true effective (RMS) value.

**Temperature.** Two magnets and a steel strip press the probe against the tank, with foam behind it to keep the wind off. The outside is cooler than the oil, by an amount that depends on wind, sun, paint and height. **Surface temperature is not oil temperature.** To learn the difference, compare it with the transformer's own oil thermometer, if it has one, on a hot day at high load. Otherwise watch for change: a tank that runs hotter than usual at the same load and weather needs a look.

**The limits are the owner's decision.** We cannot give right numbers for your transformer. As a starting point:

- In India, [a distribution company's specification based on IS 1180](https://www.mahadiscom.in/supplier/wp-content/uploads/2018/09/10kva-25-kva-dist.transformer-spec-revision-dtd.-20.04.2018.pdf) allows the oil at the top to get 35 °C warmer than air of up to 50 °C, so 85 °C. The sensor starts with a warning at 75 °C on the outside. **That is our guess.** Read the nameplate, and ask the owner.
- There is **no warning about current until you set one**, apart from a clamp that carries more than 120 % of its rating. The current at full load is the rating in kVA × 1000 ÷ (1.732 × 433 V):

| Transformer | Full load, each phase | Clamp, `clamp_amps` |
|---|---|---|
| 25 kVA | 33 A | 100 A |
| 63 kVA | 84 A | 100 A |
| 100 kVA | 133 A | 200 A |
| 160 kVA | 213 A | 300 A |
| 250 kVA | 333 A | 400 A |
| 400 kVA | 533 A | 600 A |
| 500 kVA | 667 A | above the range of the clamps we found |

This is for three phases with 433 V between them. A single-phase transformer is different: take the value from its nameplate. The cable must fit the clamp's opening too, 36 mm for the ones listed here.

## Parts and cost

It costs about **₹15,300, and ₹11,574 of that is for the three clamps** at the only price in rupees that we found, for single imported ones. In China the same kind is offered at about US$7 to 8 each in quantity, before freight and duty, so a series could cost far less. Prices are before delivery, seen in December 2026, so check them before you order. Those marked "est." are our estimates. The [receiver](https://github.com/boodskap/lora-receiver#parts-and-cost) costs about ₹3,100 and serves many sensors.

| Part | Qty | About ₹ |
|---|---|---|
| **Clamps** | | **11,574** |
| Split-core current clamp, **0.333 V output, load resistor inside**, 36 mm opening, rated for your current, such as YHDC SCT036TS ([import listing](https://www.ubuy.co.in/), search for the type) | 3 | 11,574 |
| **Electronics** | | **2,344** |
| Seeed XIAO nRF52840 with Wio-SX1262 kit, antenna included ([Robocraze](https://robocraze.com/products/seeed-studio-xiao-nrf52840-module-wio-sx1262-kit-for-meshtastic)) | 1 | 1,519 |
| ADS1115 converter board ([Robocraze](https://robocraze.com/products/16-bit-i2c-4-channel-ads1115-module)) | 1 | 149 |
| DS18B20 probe, 6 × 50 mm steel tip, 2 to 3 m of **silicone** cable. The common PVC cable goes soft and brittle on a hot tank | 1 | 200 (est.) |
| LiPo cell 503035, 3.7 V 500 mAh, with protection board (price of a similar cell) | 1 | 299 |
| JST plug and socket with wires, 2-pin ([Probots](https://probots.co.in/jst-sm-2-pin-connector-pair-15cm-wire.html)) | 1 | 39 |
| Solar panel, 5 V 60 mA, 68 × 37 mm ([iFuture](https://ifuturetech.org/product/0-3w-5v-60ma-solar-panel-with-wire/)) | 1 | 75 |
| KSD9700 heat switch, 40 °C, normally closed ([iFuture](https://ifuturetech.org/product/ksd9700-250v-5a-plastic-thermostatic-temperature-switch-nc-40-c/)) | 1 | 25 |
| 1N5819 Schottky diode ([Quartz Components](https://quartzcomponents.com/products/1n5819-shottky-barrier-diode)) | 1 | 3 |
| 1N4733A zener diode, 5.1 V 1 W ([pack of 5](https://www.electroncomponents.com/5V1-Zener-Diode-1W-IN4733)) | 1 | 15 |
| Resistors 100 Ω (2), 1 kΩ (3), 4.7 kΩ, 100 kΩ (2), 1 MΩ (3); capacitors 100 nF and 10 µF | | 20 (est.) |
| **Cable and fixing** | | **934** |
| PG9 nylon cable gland with its nut, for 4 to 8 mm ([Flyrobo](https://www.flyrobo.in/pg9-waterproof-ip68-nylon-plastic-cable-gland-connector)) | 1 | 14 |
| Outdoor cable with four twisted pairs, such as outdoor Cat6, round, 5 to 8 mm thick | 1 m | 40 (est.) |
| Junction box, IP65, about 100 × 100 × 50 mm, with 5 cable glands and an 8-way terminal | 1 | 250 (est.) |
| Stainless strip 80 × 20 × 2 mm with two 4.5 mm holes 60 mm apart; two **ferrite** pot magnets, 25 mm, with M4 thread; two M4 × 6 mm stainless screws | 1 set | 300 (est.) |
| Stainless wire rope, 1 to 1.5 mm, 1 m, with an M4 ring lug and a clamp: the strip's safety wire | 1 | 30 (est.) |
| Silicone foam pad 22 × 20 mm, 3 mm thick, and thermal paste | | 100 (est.) |
| Two stainless steel bands, up to 7.5 mm wide and coated, or four 4 × 40 mm pan head screws | | 200 (est.) |
| **Printing and assembly** | | **450 (est.)** |
| ASA, about 160 g; small screws as below; neutral-cure silicone, foam tape and soft foam that do not conduct, insulating tape, thin wire, heat-shrink with glue inside | | 450 |

Take **ferrite** magnets. Common neodymium ones lose their strength for good at about 80 °C, which a tank can reach.

**Screws**, all stainless steel:

| Screw | Qty | For |
|---|---|---|
| **M2.5 × 14 mm** pan head | 3 | Tray to base. Do not use 10 mm here: they barely grip, and the boards could shift onto the battery |
| M2.5 × 10 mm pan head | 4 | Hood |
| M2.5 × 12 mm countersunk, with plain nuts | 4 | Sunshade to hood |
| M2.5 × 14 mm pan head | 4 | Shelf to base, from below. Longer ones can come through beside the battery |

## Printing

The STL files in [`hardware/stl`](hardware/stl) are already turned the right way up, and by our check none needs supports. [One 3MF file](hardware/case_asa.3mf) holds everything, with the settings below. [The STEP file](hardware/transformer_monitor.step) is there for changes in CAD, and [`hardware/source`](hardware/source) has the design in text form. Print all of it in **ASA**. No printed part touches the hot tank.

| File | Copies | Walls, infill | |
|---|---|---|---|
| `shelf_mount` | 1 | **6, 50%** | Carries the case and holds the cable's gland. For a flat board, or a flat pole face at least 74 mm wide. Prints upside down |
| `base`, `sunshade` | 1 each | 4, 30% | The solar case, shared with other sensors. This base has an 8.5 mm cable hole, so do not take one from another sensor |
| `hood` | 1 | 4, 20% | |
| `tray` | 1 | 3, 40% | |
| `spacer_print_4` | 4 | solid | |
| `wire_sleeve` | 1 | solid | |

Use a 0.4 mm nozzle and 0.2 mm layers. Do not print the shelf with fewer walls or less infill, and do not use one whose layers come apart.

## Wiring

There are two ways to build it: wire it by hand as shown here, or use the [circuit board](#circuit-board). The diagram is also in [a PDF](docs/wiring_diagram.pdf) for printing.

![Wiring diagram with every part named](docs/images/wiring.png)

### First cut the D0 pin

Do this **before you join the XIAO and the radio board**. Here D0 reads the probe. By Seeed's board files, the radio board has a 10 kΩ resistor from D0 to 3V3 and a button from D0 to GND. They would disturb the probe, and pressing the button would short it.

1. Hold the XIAO with its USB socket at the top. D0 is the first pin on the left. Cut that one pin flush with its black strip, so that it cannot enter the radio board. If the strip is not soldered yet, pull that pin out of it instead.
2. Solder the battery socket's lead to the BAT pads under the XIAO, because the radio board will cover them. Solder a wire to D0 on the XIAO itself.
3. Join the two boards. With no battery, no USB and nothing else on the D0 wire, measure between D0 and 3V3. **The meter must not show about 10 kΩ.** If it does, the pin still touches.

### Connections

| From | To |
|---|---|
| Panel + | Heat switch, first leg |
| Heat switch, second leg | 1N5819, plain end |
| Heat switch, second leg | 1N4733A zener, striped end |
| 1N5819, striped end | XIAO 5V |
| 1N4733A zener, plain end | GND |
| Panel − | GND |
| Battery +, through the plug | XIAO BAT+ pad |
| Battery −, through the plug | XIAO BAT− pad |
| 3V3 | ADS1115 V, and one end of the 100 Ω for the probe |
| GND | ADS1115 G and ADDR |
| D6 | ADS1115 SDA |
| D7 | ADS1115 SCL |
| D0 | 4.7 kΩ to 3V3, and 100 Ω to core **S** of the cable |
| The probe's 100 Ω, other end | Core **V** of the cable, with 100 nF to GND |
| GND | Core **G** of the cable |
| ADS1115 A0, A1, A2 | Each through its own 1 kΩ to cores **1**, **2** and **3** |
| Cores 1, 2 and 3 | Each with 1 MΩ to GND. Do not leave these out: they show when a wire is broken |
| ADS1115 A3 | Both cores **C** of the cable, and the half supply |
| Half supply | 100 kΩ to 3V3, 100 kΩ to GND, and 10 µF to GND |

**In the cable,** use the twisted pairs like this: 1 with C, 2 with C, 3 with V, S with G. Write down the colors.

**In the junction box,** on the 8-way terminal:

| Terminal | To |
|---|---|
| 1, 2, 3 | One wire of the clamp on phase 1, 2 or 3. Which of its two wires does not matter |
| C and C | The other wire of all three clamps |
| V | The probe's VDD, usually red |
| S | The probe's data, usually yellow or white |
| G | The probe's GND, usually black |

If you use fewer than three clamps, join each unused terminal 1, 2 or 3 to C. Otherwise it counts as a broken wire. Some probes have other wire colors, so check the seller's page. The radio board uses D1 to D5 and D8 to D10, so leave those free.

**Run the ADS1115 board from 3V3, never from 5V.** Its order of pins differs between makers: go by the printed letters.

## Circuit board

The pictures of the board are [further up, beside the other pictures of the product](#how-it-fits-together).

The board replaces the wiring above. The radio boards are the same bought ones, and the program does not change. The pictures of the radio boards are simplified.

> [!IMPORTANT]
> This board has been designed and checked on a computer only. Nobody has made or tested one. Have someone qualified review it before you order it. This is version 0.1.

**Try its shape on paper first.** Print the [paper template](hardware/pcb/fabrication/transformer_monitor_paper_template.pdf) on A4 at 100 % ("Actual size"), check its rulers, stick it on card, cut it out and lay it in the printed case. It shows the outline, the screw holes and the height, not the circuit.

**What is different from the hand wiring**

- The D0 pin does not have to be cut, because D0 is not joined to the LoRa board here.
- A transistor (Q1) is meant to keep a reversed battery away from the XIAO. Still check the polarity with a meter.
- Three surge protection chips (U4 to U6, USBLC6-2SC6) sit at the cable's plug. They are meant for static and distant lightning, not for a direct or near strike.
- The battery, panel, heat switch and cable have plugs of their own size or number of pins.

**Files**, all in [`hardware/pcb`](hardware/pcb):

| File | For |
|---|---|
| `transformer_monitor.kicad_pro`, `.kicad_sch`, `.kicad_pcb` | Editing in KiCad 9 |
| [`fabrication/transformer_monitor_gerbers.zip`](hardware/pcb/fabrication/transformer_monitor_gerbers.zip) | The board maker |
| [`transformer_monitor_parts_list.csv`](hardware/pcb/fabrication/transformer_monitor_parts_list.csv), [`transformer_monitor_placement.csv`](hardware/pcb/fabrication/transformer_monitor_placement.csv) | Assembly. Whoever orders fills in the shop's part numbers and looks at each part's direction in the maker's preview |
| [`transformer_monitor_schematic.pdf`](hardware/pcb/fabrication/transformer_monitor_schematic.pdf), [`transformer_monitor_assembly_drawing.pdf`](hardware/pcb/fabrication/transformer_monitor_assembly_drawing.pdf) | Reviewing and building |
| `transformer_monitor.step` | The board in 3D |
| `board.py`, `fit.json` | How the board was made and checked against the case |

**To order:** 2 layers, 1.6 mm thick, lead-free finish. The maker can fit the small parts. The plugs, the converter board and the two radio boards are soldered by hand. The board is not in the cost table, because we have not asked for prices.

| Plug | Type | For |
|---|---|---|
| BATTERY | JST PH, 2 pins | The battery. Its + and − are printed beside it. The plug pair in the parts list above is another type |
| SOLAR | JST XH, 2 pins | The panel |
| HEAT SW | JST XH, 3 pins | The heat switch, on the two outer pins |
| CLAMPS + PROBE | JST XH, 8 pins | The cable: **1, C, 2, C, 3, V, S, G** as printed, the same letters as in the wiring table |

**Putting it together**

1. Solder the small parts, or have the board maker do it, then the four sockets.
2. Solder a short stiff wire to each BAT pad under the XIAO, standing straight down. Plus and minus are marked on the XIAO and on the board. Put the XIAO on with the wires through the two inner holes. Check that they touch nothing else, solder the 14 pins and then the two wires, and cut them to 2 mm or less.
3. Solder two 1 × 7 pin rows for the LoRa board, and plug it on **face down, with its button at the end marked BUTTON**. The wrong way round puts the supply on the wrong pins. Fit the antenna.
4. Solder the ADS1115 board flat on its 10-pin row, with its parts up and its body toward the 8-pin plug. **Compare the letters first:** pin 1, at the board's end, is V, then G, SCL, SDA, ADDR, ALRT, A0, A1, A2 and A3. If yours has another order, do not use it here. Cut the pins on both sides to 2 mm or less.
5. Check with a meter that BAT+ and GND, 3V3 and GND, and 5V and GND are not joined.
6. Power it by USB first, without the battery, and load the program. Then unplug the USB, check the battery's polarity with a meter, and plug the battery in.

**In the case:** use no screws for the board, because the battery is right below. The tray's cable tie slots cannot hold it either: use tape and a foam pad.

1. **Cut every pin under the board to 2 mm or less.** Put insulating tape over the heads of the tray's three steel screws. Two of them lie right under the board, and a long pin that touches one could cause a short.
2. Lay the board on the tray on 2.5 mm thick foam tape that does not conduct. The wires come up through the opening in the corner that the board leaves free.
3. Stick a pad of soft foam that does not conduct, about 10 × 12 mm and 7 mm thick, on the flat top of the LoRa board. It goes between the two rows of pin tips, at the end away from the button. In our 3D model the gap from there to the hood's roof is 5.7 mm. Measure yours, and take foam that is 1 to 1.5 mm thicker than your gap.
4. Close the hood. It should touch the pad lightly and so keep the board down. If you have to press the hood to close it, the pad is too thick.

**Not confirmed from a maker's drawing:** the height of the LoRa board's sockets (we took 8.5 mm), the thickness of both radio boards (1.2 mm), and the size and pin order of the ADS1115 board (28 × 18 mm, ten pins), which we took from common ones. Compare them with your parts before you order.

## Loading the firmware

The program loads from the Arduino IDE over USB-C. **On a hand-wired unit, cut the [D0 pin](#first-cut-the-d0-pin) before you join the boards. Always fit the antenna before you power the radio.**

1. In Preferences, add this board address: `https://files.seeedstudio.com/arduino/package_seeeduino_boards_index.json`
2. In Boards Manager, install **Seeed nRF52 Boards**. In Library Manager, install **RadioLib 8.0.0** and **OneWire**.
3. Open `firmware/transformer_monitor`, choose **Seeed XIAO nRF52840**, and upload. If the port does not appear, press the reset button twice quickly. Do that too when the solar panel is plugged in: to save power the sensor turns its USB part off in the sun, and looks for a computer only every ten minutes. Or unplug the panel first.

**Then give it the key of your home.** Until then it speaks with a key that is published in this repository, so anybody could pose as your sensor. On the receiver's page, open **Add a sensor** and press **Show the line**. With the sensor on USB, open the Serial Monitor, with line ending "New Line", send that line, and close the Serial Monitor again. You can do this now, before you close the case.

A green light on the XIAO blinks once when it starts. Five red blinks mean that the radio was not found.

## Assembly

On a hand-wired unit, first [cut the D0 pin](#first-cut-the-d0-pin). Load the firmware. Finish all soldering before the battery goes into the case. If the battery's plug is the wrong way round for yours, change it **one wire at a time**, so that the two bare ends can never touch.

1. Put the gland through the shelf from below, with its nut in the pocket on top, and tighten it. Screw the shelf to the base from below with four **M2.5 × 14 mm** screws, snug and no further.
2. Take the outer jacket off the last 120 mm of the 1 m cable. Push it up through the gland until the jacket ends just above the nut, and lead **only the eight thin wires** through the base and up through the tray's corner opening. Tighten the gland's cap, and pull on the cable by hand: it must not slip.
3. Tape the battery to the base with the heat switch touching it. Screw the tray over them with **three M2.5 × 14 mm** screws. No wire may be pinched, or lie across the battery.
4. Join the eight wires, and write down which color is **1, C, 2, C, 3, V, S** and **G**.
5. Lay the circuit board on the tray [as described above](#circuit-board). For a hand-wired unit, lay the radio stack and the converter board on 2.5 mm foam tape that does not conduct, and stick a pad of soft foam on the radio stack, 1 to 1.5 mm thicker than the gap to the hood's roof and clear of the sunshade's nuts. Do not put cable ties round the tray.
6. Stick the LoRa antenna flat inside the hood's long wall.
7. Screw the sunshade to the hood through the four spacers with the M2.5 × 12 mm screws and nuts. Bond in the panel, and seal its edge, the wire sleeve, the screws and the cable's hole in the base with neutral-cure silicone. Let it dry for a day.
8. Lead the cable's other end into the junction box through a gland, and join the eight cores to the terminal in the same order.
9. Check the battery's + and − with a meter, plug it in, and close the hood with four M2.5 × 10 mm screws.
10. **Make the strip for the probe.** Screw the two magnets under the ends of the strip with the M4 × 6 mm screws. Put the safety wire's ring lug under one screw head. Stick the foam pad in the middle, between the magnets. A longer screw would push the magnet off the tank.

## Test it on the table

Do this before anybody climbs a pole. It needs no mains wiring that you open.

1. Join the clamps and the probe to the junction box, and set up the receiver as [below](#setting-it-up). Leave USB unplugged.
2. All three currents should read 0 A and `sensor_fault` should be off. Pull one clamp's wire out of its terminal: after two to three minutes `sensor_fault` must come on, and that phase must disappear.
3. Compare each clamp with a clamp meter. A household lead carries far too little for a 400 A clamp, but **ten to twenty turns** of one insulated wire through the opening count ten to twenty times. An electrician can make such a test lead. Below 0.5 % of its rating, the sensor shows 0 A.
4. Stand the probe in warm water beside a good thermometer.
5. Set `high_c` just above the present reading and `alarm_delay_min` to 1, warm the probe, and see the warning arrive. Set both back.

## Fitting it

**For the authorised electrician only, with the transformer off on both sides, tested dead and earthed.** See [Electrical safety](#electrical-safety).

1. **Choose the places first.** The case goes in the sun on the low-voltage side, below the terminals, out of reach of passers-by, and **not on the tank**, where the battery would get too hot. All leads must stay on the low-voltage side. The case weighs little, but nothing may be able to fall on somebody.
2. **Fix the case** upright with four 4 mm **pan head** screws on a board, or with **two steel bands** through the two slots, on a flat pole face or channel at least 74 mm wide. Do not strap it to a round or thinner pole: we have not checked that. No band may touch a cable.
3. **Tie the cable down within 10 cm of the case.** Then a tug pulls on the pole and not on the gland.
4. **Fix the junction box** below the case, with its glands pointing down.
5. **Put a clamp round each phase cable,** as far from the terminals and the tank as you can. Each goes round **one insulated phase cable only**, never round the neutral or two phases together. If a phase has several cables side by side, all of them must go through the same clamp, or the reading is too low. Close it until it clicks, and check that its two faces are clean and meet. Hold it with a cable tie round its body, and another round the cable below it, so that it cannot open or slide.
6. **Fit the probe** on the low-voltage side of the tank, on a flat, clean, painted spot in the shade, below the oil level and well below the terminals. Put thermal paste on the steel tip, lay it upright against the tank, and set the strip over it. The magnets must sit flat. Fins are too thin: use the tank wall.
7. **Fasten the safety wire** to a fixed part of the transformer that the owner agrees to, short enough that a falling strip can reach no terminal.
8. Tie all leads down every 20 to 30 cm, away from sharp edges and from the tank, with a drip loop at each gland. Nothing may hang loose.
9. Look at the receiver before switching on: 0 A on all phases, a believable temperature, no fault.
10. After switching on, compare the three currents with the utility's own clamp meter, and write both down with the time.

**Afterwards,** have it looked at when the transformer is inspected anyway, at least once a year: clamps closed, magnets tight, ties and bands whole, shelf not cracked or chalky.

## Setting it up

1. Set up the [LoRa Receiver](https://github.com/boodskap/lora-receiver) with its **current firmware**: versions from before 26 December 2026 do not know this product. The sensor gets its own card on the receiver's web page.
2. Open the card's settings, and give it a name that says where it is.
3. **Set `clamp_amps` to the number on your clamps.** With the wrong number every current is wrong.
4. **Set `high_amps`.** Until you do, there is no useful warning about current.

| Setting | At first | What it does |
|---|---|---|
| `clamp_amps` | 400 | The current at which your clamps give 0.333 V |
| `high_amps` | 5000, which means off | Warn when any phase carries more than this |
| `high_c` | 75 °C | Warn when the tank's outside is hotter. A guess of ours: ask the owner |
| `alarm_delay_min` | 10 | Over a limit for this many minutes before it warns |
| `period_s` | 900 | Seconds between reports |

It reports:

| Name | Meaning |
|---|---|
| `temperature` | The outside of the tank, not the oil |
| `phase_1`, `phase_2`, `phase_3` | Current of each phase in amperes |
| `alarm` | One of the limits has been passed for long enough. The readings show which. It ends when the tank is 3 °C below its limit and the currents 5 % below theirs. It is left out when something is broken and there was no warning before |
| `sensor_fault` | The probe or a clamp's wire is broken, or the converter does not answer. The readings concerned are left out |
| `temperature_c` | Inside the case |
| `battery_mv`, `charging`, `battery_low` | Its battery |

### Settings over USB

**Only on the table, with the cable off at the junction box.** Open the hood, connect the sensor by USB and open the Arduino IDE's Serial Monitor at any speed, with line ending "New Line". Type `help` for the commands and `show` for the settings, for example `set high_amps 133`. Close the Serial Monitor and the sensor starts again with them.

## Using a LoRaWAN gateway

You need a LoRaWAN gateway in range and a network server, such as The Things Stack or ChirpStack 4. The home receiver is not a LoRaWAN gateway. The firmware is set to India's IN865 band. For another country, change `LORAWAN_REGION` in `config.h`, and check that your antenna and the home receiver's frequency are allowed there.

1. Connect the sensor by USB as [above](#settings-over-usb) and type `show` to see its DevEUI. Register it on your network server as an OTAA device, Class A, LoRaWAN 1.0.4 with regional parameters RP002-1.0.4, and then type:
   ```
   joineui 0000000000000000
   appkey  <the 32 digits from the network server>
   link lorawan
   ```
2. Paste [`lorawan/payload_formatter.js`](lorawan/payload_formatter.js) into the network server, for uplinks and downlinks. It gives the same names as the table above.
3. To pass readings on to Boodskap, follow the LoRaWAN steps in your Boodskap Space.

A sensor that has its keys can also be moved from the receiver's web page. If it cannot join in six tries, it comes back to the receiver by itself.

Settings can be changed with a downlink on port 1. The sensor takes it after its next reading.

| JSON, with the formatter | Bytes | What it does |
|---|---|---|
| `{"period_minutes": 30}` | `00 01 90 1C` | Minutes between reports, 1 to 720 |
| `{"high_c": 80}` | `00 26 A0 01` | Warn when the tank's outside is above 80 °C |
| `{"clamp_amps": 200}` | `00 57 90 03` | The clamps are rated for 200 A |
| `{"high_amps": 133}` | `00 58 8A 02` | Warn above 133 A on any phase |
| `{"alarm_delay_min": 20}` | `00 1A 28` | Wait 20 minutes before a warning |
| `{"link": "receiver"}` | `02` | Go back to the receiver |

The sensor keeps within 30 seconds of sending a day, which is The Things Network's fair use limit. On a slow link it therefore reports less often than you asked, and the currents may be left out of a report that has no room for them. The temperature and the warning go first.

## Battery life

**This is an estimate. Nothing has been measured.** With a report every 15 minutes to the receiver, the sensor should use about 6 mAh a day, most of it for the radio board. A 500 mAh cell would then last **about two months without sun**. LoRaWAN over a long distance uses more. In direct sun the panel should refill a day's use in an hour or two.

Below 3.55 V it reports only once an hour. Below 3.3 V it **measures nothing and gives no warnings** until it is charged. Look into it when the receiver has not heard from it for a while. The heat switch stops charging by the sun above 40 °C, so on hot afternoons it charges only in the morning and evening. Charge it by USB on the table only, on a surface that cannot burn, and with somebody near.

## Limits and cautions

- **Not a protection device:** see [the top of this page](#transformer-monitor).
- **What it does not notice.** A clamp that is not closed fully reads too low, and one that fell off or has its two wires touching reads 0 A. **A blown fuse or a lost phase shows only as 0 A on one phase, without a warning.** A probe that has come off the tank reads the air.
- **Three phases, no neutral.** A load that is badly shared overheats the neutral too. This does not measure it.
- **Accuracy.** The clamp's maker states 0.5 to 1 %. Add about 1 % for the converter, more below a tenth of the rating. The clamps can only measure alternating current. The DS18B20's maker states ±0.5 °C to 85 °C, and cheap probes often hold copies. The error of the place, the outside of a tank in sun and wind, is much bigger.
- **Heat.** The clamps that we found are rated for air up to 60 °C only. Cables near the terminals can be hotter, so fit them further down.
- **Lightning.** A transformer is where surges arrive. The protection chips are for static and distant strikes. Expect to lose units.
- **Rain.** The case sheds rain but is not sealed. No test for its rating was made.
- **Strength is only simulated.** Our goal was an estimated margin of 2. The shelf, in ASA at 60 °C with the settings above, gave 3.2 to 5.7 for a brief 100 N (about 10 kg) at the top of the case on four screws, and 4.1 to 4.8 with two bands on a flat face. A sudden tug of 200 N on the cable gave **2.0, just the goal**, which is why the cable is tied down. No print was tested. One with badly bonded layers could break at a little under 100 N, and at about 120 N on the cable. Screws, bands, the gland's grip, the magnets and the case were left out.
- **Battery.** Do not use a swollen, dented or unprotected cell. If the case has been crushed, take it outside and do not charge it.
- **Privacy.** Readings to the receiver are signed, so they cannot be forged without your key, but anybody in range can read them. They tell how much power a place uses. LoRaWAN encrypts them.
- **Radio rules.** The link to the receiver uses 865.4 MHz, in India's licence-exempt 865 to 868 MHz band. Other countries have other rules.

**What we could not confirm:** an Indian seller and price for clamps with 0.333 V output, the maker's own drawing of the clamp, how well the magnets hold on thick paint and a shaking tank, and how much cooler the outside is than the oil.

## Packaging

![The open box from above, with the transformer monitor and its parts in their thermocol pockets](docs/images/packaging_open.png)

A snug cardboard box, 310 x 245 x 125 mm inside, with pockets cut from flat thermocol (EPS) sheets. [`packaging`](packaging) has the cutting files, full-size paper patterns and a packing guide, with notes on sending the battery. It is a design: nothing has been cut or drop-tested yet.

## To make this a product

This design is free to take and improve. What we would do next:

**Test what is untested**

- The clamps and converter against a reference from 1 to 120 % of the rating, cold and at 60 °C.
- The outside temperature against the oil's, on several transformers, through a summer.
- Surges and insulation: what happens to the unit and the clamps when the tank's potential jumps. This decides whether it can be sold at all.
- Magnets, strip and clamps on a shaking tank for a year. The shelf loaded until it breaks.
- Radio range beside a steel tank and in rain, and battery life on hot days.

**Improve**

- Isolate the probe from the electronics, with a rated barrier.
- Warn by itself about a lost phase, a badly shared load, and a tank that is hotter than its load explains.
- Measure the voltage of each phase through a certified, fused and isolated transducer, and so the power and energy.
- Add the oil level, the neutral's current, and whether the box has been opened or tilted.
- Keep the readings on the unit and send the missing ones later.
- Mould a sealed case (IP66 or better) with M12 connectors, and use a battery that is made for heat.
- Make one board with its own certified radio module, in place of the carrier board and the bought ones. Give every unit its own radio key at the factory.

**Standards and approvals to look at** (a starting point: we have not checked the design against them)

| Subject | Where to look |
|---|---|
| Working on it | The Central Electricity Authority's safety and supply regulations in India, the utility's permit rules, IEC 60364 |
| Distribution transformers | IS 1180 (Part 1), IS 2026, IEC 60076 (part 7 for loading and temperature) |
| Safety of measuring equipment and clamps | IEC 61010-1, IEC 61010-2-032, with the overvoltage category at a transformer |
| Current transformers | IEC 61869-1, -2 and -10 |
| Water and dust | IEC 60529 (IP rating) |
| EMC and surges | IEC 61326-1, IEC 61000-4-5, IEC 61000-6-5 for substations |
| Radio | Equipment type approval from the WPC wing in India, EN 300 220 in Europe, FCC Part 15 in the USA, which uses another band |
| Battery | IS 16046 / IEC 62133-2 and India's BIS registration, UN 38.3 for transport |
| Materials and waste | RoHS, India's e-waste and battery waste rules |
| Connected products | ETSI EN 303 645, LoRaWAN certification by the LoRa Alliance |

## In this repository

| Folder | What is in it |
|---|---|
| [`firmware/transformer_monitor`](firmware/transformer_monitor) | The program. `transformer_monitor.ino`, `transformer_logic.h` and `clamps.h` are about the transformer. `sensor_node.h` and `sensor_link.h` are shared with other sensor products and come from the [receiver's repository](https://github.com/boodskap/lora-receiver) |
| [`lorawan`](lorawan) | Payload formatter for The Things Stack and ChirpStack |
| [`hardware`](hardware) | STL, 3MF and STEP files, the source of the 3D model, and the [circuit board](hardware/pcb) |
| [`docs`](docs) | Wiring diagram and pictures |
| [`tests`](tests) | Checks that need no hardware: `tests/run.sh` |
| [`packaging`](packaging) | Cardboard box and thermocol insert: cutting files, paper patterns and the packing guide |

## License

[MIT](LICENSE). The program uses [RadioLib](https://github.com/jgromes/RadioLib) and [OneWire](https://github.com/PaulStoffregen/OneWire), which have MIT-style licenses too. The 3D models of standard parts in the circuit board's STEP file come from [KiCad's library](https://gitlab.com/kicad/libraries/kicad-packages3D) (CC BY-SA 4.0, with an exception for designs).
