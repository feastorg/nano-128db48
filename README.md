# nano-128db48

A Nano-format AVR128DB48 development board with the Arduino Nano Every's pin map:
AVR128DB48-I/PT (TQFP-48), CH340X USB-UART on USB-C, TPS54202 buck from VIN. 43.18 × 17.78 mm,
four layers, parts on both sides.

It is [nano-4809](https://github.com/feastorg/nano-4809) r1 with the MCU changed: all 48 pins of the
AVR128DB48 match the ATmega4809's by position and function, except pin 14, which supplies port C
(VDDIO2). JP2 picks that supply.

**Board:** KiCad project in [`hardware/`](hardware/) · details in [`grain.yaml`](grain.yaml)

## Status

- Revision: r1, in design, not ordered. Nothing has been built or tested.
- Known issues and the remaining work: [open issues](https://github.com/feastorg/nano-128db48/issues).

## Port C voltage (JP2)

- JP2, on the bottom, picks VDDIO2, the supply of port C. As built it is bridged to `5V`. For 3.3 V,
  cut the bridge and join the middle pad to `3V3`.
- Port C holds D0 (RX), D1 (TX) and D4. At 3.3 V these three pins drive 3.3 V and must not see 5 V;
  every other pin stays at 5 V. On a BREAD Slice D4 is SYNC, so leave JP2 at 5V there.
- The MVIO fuse (SYSCFG1, MVSYSCFG) ships as dual supply, which suits both positions (Microchip
  DS40002247B, 8.8.2 and 19.3.2). When VDDIO2 is missing, port C's pins are tri-stated.
- The 3.3 V comes from U4 (AP2112K-3.3), which also feeds the header's 3V3 pin.

## Layout

- As on nano-4809, apart from the tracks round JP2.
- Four layers: F signals and a GND pour, In1 solid GND, In2 signals, B signals with a +5V pour
  and a GND pour under the buck. U1 sits at 45 degrees.
- The GND and +5V pours join SMD pads solid and through-hole pads (the J2 and J3 pins) through
  thermal reliefs, so the headers hand-solder.
- In2 also carries +5V: a pour east of x 30.6, and one strip from it under U1's north side,
  between the D6 lane and the D8, MOSI and MISO lanes. The strip joins the CH340X, the left-hand
  +5V area of B and U1 pin 42 with C7 to the buck's output.
- Buck (TI SLVSDG7A section 10): U3 and its input caps on B; L1 (3 mm tall) on F, so B stays
  under the headers' 2.5 mm insulator. SW goes from U3 pin 2 to L1 and to the boot cap C17 on
  In2; the output caps C18, C19 and C22 sit on B under and beside L1, tied to it by two vias
  and a B run.
- USB: D+ and D- run 1.5 to 1.9 mm apart from J1 to U5 and 0.35 mm apart from U5 to U2, 12.2
  and 12.8 mm of track. The CH340X is full speed (12 Mbit/s), where the pair's impedance does not
  matter, so the board needs no impedance control.

## Programming

- The CH340X (U2) bridges USB to USART3 on its alternate pins, PB4 (TX) and PB5 (RX), as on
  nano-4809. Uploads use an Optiboot bootloader on that port, set up in [Firmware](#firmware).
- The TX and RX LEDs show the bridge's side of the link, as on nano-328p and Arduino's boards.
  D4 (red, TX) sits on MCU_RX and lights while the CH340X sends to the MCU; D3 (green, RX) sits
  on MCU_TX and lights while the MCU sends to the CH340X. D5 (yellow) is L on D13, D1 (green)
  is power.
- The bootloader goes on once, over UPDI, through the pads TP1 (UPDI, through R6 470R), TP2
  (+5V) and TP3 (GND). That step must also set the reset pin to RESET (fuse SYSCFG0
  RSTPINCFG): as shipped there is no external reset (DS40002247B, 8.8.2).
  The command is under [Firmware](#firmware).
- The test pads are 1.0 mm round pads on F, by the reset circuit, in a triangle for pogo pins.
  Centres in mm from the board's top-left corner (the USB end, J2 along the top): TP1 (30.6,
  4.6), TP2 (31.6, 6.4), TP3 (32.6, 4.6).
- Auto-reset: the CH340X's pin 6 is DTR# when R5 joins it to pin 5 (WCH CH340DS1 V3C, 5.3).
  DTR# falling pulls RESET low through C10; D6 clamps the rising edge to +5V.
- JP1 picks the auto-reset source and ships bridged 1-2 (DTR#). Bench-check auto-reset on the
  first boards. If DTR# does not reset the board, cut the 1-2 trace and bridge 2-3, which takes
  RTS# (pin 4) instead.

## Firmware

[`firmware/`](firmware/) is a [PlatformIO](https://platformio.org/) project with a bring-up test
program. I have not run any of it on a board yet: neither the bootloader step, nor the upload, nor
the program.

```sh
pio run -d firmware
```

It uses [DxCore](https://github.com/SpenceKonde/DxCore) and Optiboot on USART3 at 115200 baud.
DxCore has no Nano pin numbering, so [`firmware/variants/`](firmware/variants/) adds it: D0 to D13
and A0 to A7 are 0 to 21, and `PIN_PA0` to `PIN_PF6` follow from 22. `Serial` is the USB port,
`Serial1` is D0 and D1. The MCU runs at 24 MHz from its internal oscillator.

### First upload: the bootloader, once per board

It takes a SerialUPDI adapter (avrdude's `serialupdi`) at 5 V and two wires, soldered to the pads by
the reset circuit. Power the board from its own USB-C port and leave the adapter's 5V open:

| Adapter | Board |
| --- | --- |
| UPDI | TP1 (UPDI) |
| GND | TP3 (GND) |

To power the board from the adapter instead, connect its 5V to TP2 (+5V) and leave the USB-C port
unplugged.

The adapter can be any of these:

- A ready-made SerialUPDI adapter.
- A plain 5 V USB-serial adapter. Its RX is the UPDI wire. Join its TX to that wire through a small
  Schottky diode such as a BAT54, band towards TX. Many adapters have 1 to 2.2 kΩ in their TX line; if
  yours has none, put 470 Ω in series with the diode. Without a diode, use a resistor that makes 4.7 kΩ
  in total with the adapter's own; [it is less
  reliable](https://github.com/SpenceKonde/AVR-Guidance/blob/master/UPDI/jtag2updi.md).
- A spare 5 V Arduino Uno or classic Nano as that USB-serial adapter. Wire its RESET to its GND, so its
  MCU stays off the serial lines; it needs no sketch. Its pin 1 (TX) is then the UPDI wire, and its
  pin 0 (RX) joins it through the diode, band towards pin 0, or through 3.9 kΩ. These boards have 1 kΩ in
  both lines already. I worked this out from their schematics and have not tried it.

The 470R that the UPDI line needs is on the board (R6), so add none at TP1. With both USB cables in there
are two serial ports, so name the adapter's, not the board's:

```sh
pio run -d firmware -e nano_128db48_bootloader -t bootloader --upload-port /dev/ttyUSB0
```

This writes the fuses, then Optiboot. The ones that matter here: SYSCFG1 0x0E (dual supply, for
JP2), SYSCFG0 0xC9 (PF6 is RESET), BOOTSIZE 0x01 (512 bytes for Optiboot) and BODCFG 0x54 (brown-out
at 2.7 V). Keep `board_hardware.mvio_enable = yes` in any other project for this board: without it
PlatformIO writes SYSCFG1 0x16, single supply, where VDDIO2 must be tied to VDD (DS40002247B, 19.2),
and JP2 at 3V3 breaks that. Optiboot blinks PA7, which is not connected, so L stays dark during an
upload.

### Normal upload

Over the board's own USB port; DTR# resets the board into Optiboot, which waits 1 s:

```sh
pio run -d firmware -t upload
pio device monitor -d firmware
```

The test program blinks L, prints a counter, scans I2C on A4/A5 (`i`) and drives one header pin at a
time (`D5 h`, `D5 l`, `x` to release), for checking the headers with a meter. It prints VDDIO2 at
start-up and refuses RST and AREF.

## Power

- VIN, 7 to 18 V: U3 (TPS54202H, 4.5 to 28 V) makes +5V. R13/R14 and
  U3's internal 1 MΩ EN pull-down start it at 5.9 V (6.3 V worst case) and stop it at 5.4 V
  (TI SLVSDG7A eq. 1 and 2).
- Ratings on VIN: U3 28 V operating and 30 V absolute maximum; C14, C15, C16 and R13 50 V. D7
  (SMAJ18A, 18 V standoff) clamps the ringing of a hot-plugged supply on the ceramic input caps.
  nano-4809 r1 has an SMAJ22A and is marked 7-21V: its clamp could pass U3's limit at 21 V.
- **Plugging in a live supply:** up to 18 V. With about 1 m of cable, the ringing on the ceramic input caps peaks near 19 V
  from 12 V and 28 V from 18 V (my estimate, not measured), against U3's 30 V absolute maximum (TI SLVSDG7A 6.1).
- VIN has no reverse-polarity protection, as on nano-328p. A reversed supply forward-biases D7
  and can destroy it.
- On USB power alone, U3's high-side body diode back-feeds about 4 V from +5V onto the VIN
  header pin. U3 stays off (EN starts it at 5.9 V), so this is harmless, and the genuine Nano
  Every does the same.
- USB: VBUS through F1 (500 mA PTC) and D2 (Schottky) to +5V. The buck's output (4.74 to
  5.16 V) and the USB path can both feed +5V at once, which is harmless: D2 keeps +5V out of
  VBUS.
- U4 (AP2112K-3.3) feeds the header's 3V3 pin from +5V.

## Bench bring-up

Check these on the first boards:

- JP2 in both positions: VDDIO2, and the levels on D0, D1 and D4.
- CRUMBS as an I2C target on A4/A5, repeated starts included.
- Auto-reset from the IDE (see JP1 above).
- +5V on USB power under load. It is VBUS less F1 and D2: about 4.4 V at VBUS 4.75 V and
  100 mA (0.08 V across F1 at its 0.8 Ω R1max, roughly 0.3 V across D2). The AVR128DB48
  runs at up to 24 MHz from 1.8 to 5.5 V (DS40002247B), so this only lowers the 5 V logic level.
- Inrush at USB attach. About 78 µF (nominal) sits behind VBUS: C5 and C6 on VUSB, and the +5V
  and 3.3 V caps through D2. USB 2.0 allows 10 µF at attach.

## Bill of materials

The schematic is the BOM. Each fitted part carries `Manufacturer`, `MPN` and `LCSC`: a JLC/LCSC
part number when JLC places it, or `hand` when it is soldered by hand (the two pin headers).
`just bom` writes `build/bom.csv`, one row per value, footprint and MPN.

- Order the bare board as a JLC standard 4-layer 1.6 mm board; it needs no impedance control.
- JLC parts sit on both sides, so the order is a two-sided Standard assembly.

## Before ordering

The pre-fab checklist and how to order from JLC are in bread-infra's
[jlc-ordering.md](https://github.com/feastorg/bread-infra/blob/main/docs/jlc-ordering.md#pre-fab-checklist).

- [ ] Pre-fab checklist passed on commit <sha>, <YYYY-MM-DD>

## Development

`just check` runs ERC and DRC (with schematic parity) on the board with kicad-cli and fails on any
error; it is the quick local gate. `hardware/Makefile` is bread-infra's KiBot build, which CI
runs: `make -C hardware erc`, `drc`, `sch_fab` and `pcb_fab` need KiBot and, for `pcb_fab`, a
bread-infra clone (`INFRA=`). On every pull request the Docs Pipeline runs bread-infra's manifest
and board validators, KiBot's ERC, DRC and fabrication outputs, and the `ok` gate over them.

## References

- [Designing Arduino Nano Hardware](https://docs.arduino.cc/learn/hardware/nano-pcb-guide/)
- Arduino Nano Every datasheet and schematic (ABX00028): [`docs/datasheets/`](docs/datasheets/)
- AVR128DB48 datasheet: [Microchip DS40002247](https://ww1.microchip.com/downloads/aemDocuments/documents/MCU08/ProductDocuments/DataSheets/AVR128DB28-32-48-64-DataSheet-DS40002247.pdf)
- What is left to do: [`docs/future-work.md`](docs/future-work.md)

## License

Hardware under CERN-OHL-S-2.0, software under GPL-3.0-or-later: see [LICENSING.md](LICENSING.md).
