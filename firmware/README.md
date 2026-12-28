# Firmware

| File | What it is |
|---|---|
| `oil-tank-receiver.yaml` | The ESPHome settings. Your sensor's ID goes in here |
| `secrets.example.yaml` | Copy it to `secrets.yaml` and fill it in |
| `oil_decode.h` | The decoder, ported from rtl_433 |
| `components/sx126x/` | ESPHome's radio component with [two changes](components/README.md) |
| `test/test_decode.cpp` | Checks the decoder with made-up signals |

How to flash it: [flashing](../docs/flashing.md).

## Radio settings

| Setting | Value |
|---|---|
| Frequency | 433.915 MHz |
| Type | FSK, 35 kHz deviation, 117.3 kHz bandwidth |
| Speed | 2000 chips a second (Manchester code, 500 us each) |
| Start mark | 12 bits, `0x555` |
| Length | 14 bytes, no checksum |

The message is 32 bits: a 16-bit ID, a status byte, and the air gap in cm. The status byte also holds the alarm, pairing and the top bit of the gap.

## Newer ESPHome versions

ESPHome has since [added the boosted gain](https://github.com/esphome/esphome/pull/24477) as an option of its own, so a later release needs only the 12-bit start mark from the changed component.

## Licence

GPL-3.0-or-later, in [LICENSE](LICENSE). ESPHome's Python files in `components/sx126x` are MIT, in [LICENSE.esphome](components/sx126x/LICENSE.esphome).
