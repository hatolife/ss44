# SS44

SS44 is a 44-key split keyboard built from two copies of the same reversible PCB and two RP2040-Zero controllers. Each half has a 4x6 matrix with 22 populated positions.

* Keyboard maintainer: Community
* Hardware supported: SS44 reversible PCB, RP2040-Zero
* Hardware source: The `ss44` KiCad project supplied with this keyboard definition

The halves communicate over a single half-duplex data line on GP29. QMK's RP2040 PIO (`vendor`) serial driver is used, so no external data-line pull-up is required.

TRRS wiring after closing the board jumpers:

* Tip: VCC (5 V)
* Ring 1: data (GP29)
* Ring 2: not connected
* Sleeve: GND

Do not insert or remove the TRRS plug while USB power is connected. A TRRS plug can momentarily short contacts while it is being inserted.

Build the firmware after setting up the QMK build environment:

    qmk compile -kb ss44 -km default

For the Vial firmware, build from `vial-qmk`:

    qmk compile -kb ss44 -km vial

When Vial requests an unlock, hold the two outermost keys on the top row.

After flashing a build with changed default key assignments, clear the stored
dynamic keymap by holding the outermost top key on the left half while plugging
in USB. Otherwise Vial may retain the previous keymap from EEPROM.

Flash the same UF2 file to both halves and connect USB to the left half. The PCB has no dedicated handedness strap, so this firmware uses a fixed left main half.

To enter the bootloader, either double-tap the RP2040-Zero reset button, hold the outer top key while connecting USB (Bootmagic), or use `QK_BOOT` on the Lower/Raise layer.
