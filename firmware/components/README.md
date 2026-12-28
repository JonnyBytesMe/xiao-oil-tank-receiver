# Changed sx126x component

`sx126x/` is ESPHome's own [SX126x component](https://esphome.io/components/sx126x/), copied from ESPHome 2026.12.2, with two changes in `sx126x_commands.cpp`. Both are marked `CHANGED for xiao-oil-tank-receiver`:

1. The receiver's boosted gain is switched on (register 0x08AC, SX1261/2 data sheet section 9.6).
2. The radio looks for the first 12 bits of the sync word instead of 16. That is the length that heard a real sensor.

Written by the ESPHome authors. C++ files: GPLv3. Python files: MIT. Full text in `sx126x/LICENSE.esphome`.
