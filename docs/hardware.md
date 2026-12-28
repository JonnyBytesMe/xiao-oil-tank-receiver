# Hardware

| Part | Qty | Notes |
|---|---|---|
| Seeed Studio [XIAO ESP32S3 & Wio-SX1262 kit](https://www.seeedstudio.com/Wio-SX1262-with-XIAO-ESP32S3-p-5982.html) | 1 | The version where the two boards click together. The kit is sold for Meshtastic and LoRa |
| 433 MHz antenna with an SMA or RP-SMA screw | 1 | Must be made for 433 MHz. The antenna in the kit is for 862 to 930 MHz |
| Panel connector on a U.FL cable, about 15 cm | 1 | Must match the antenna: SMA with SMA, RP-SMA with RP-SMA. They look alike but don't connect. Many antennas are sold with the right cable |
| 2.4 GHz antenna on a U.FL cable | 1 | For Wi-Fi. A flat stick-on one up to 42 x 12 mm fits the case |
| USB-C cable that carries data | 1 | Some only charge |
| 5 V USB power supply | 1 | |
| M3 x 16 socket head screw, plain M3 nut | 1 each | For the case |
| Wall screw, head up to 8 mm | 1 | For the case |

The case needs a connector with a 6.35 mm thread at least 9.5 mm long and a flange no wider than 11.5 mm across the flats. Check the seller's drawing.

You don't need to solder anything. The header pins can stay on or off.

## Where the radio is connected

The boards join through their own connector, so there is nothing to wire. These are the pins the firmware uses. Seeed's schematic is [here](https://files.seeedstudio.com/products/SenseCAP/Wio_SX1262/Schematic_Diagram_Wio-SX1262_for_XIAO.pdf).

| Radio | XIAO ESP32S3 pin |
|---|---|
| Clock, data in, data out | GPIO7, GPIO8, GPIO9 |
| Chip select | GPIO41 |
| Reset | GPIO42 |
| Busy | GPIO40 |
| DIO1 | GPIO39 |
| Receive switch | GPIO38 |

If your kit has the Wio-SX1262 on header pins instead, the pin numbers are different and the settings need changing.

## Fitting the antennas

Follow Seeed's [kit guide](https://wiki.seeedstudio.com/wio_sx1262_with_xiao_esp32s3_kit/) and [XIAO guide](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/). The 433 MHz antenna goes on the Wio board and the Wi-Fi antenna on the XIAO.
