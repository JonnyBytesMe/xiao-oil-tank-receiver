# Flashing

This replaces the firmware on the board, usually Meshtastic. Back it up first so you can go back. All of it is at your own risk.

You can do this on Windows, macOS or Linux with [Python](https://www.python.org/) 3.12 to 3.15. ESPHome's own guides are [here for installing](https://esphome.io/guides/installing_esphome/) and [here for the command line](https://esphome.io/guides/getting_started_command_line/).

## 1. Install ESPHome

```
pip install esphome==2026.12.2
```

That also installs `esptool`. Stay on this version: the changed radio component was made for it.

## 2. Find the board

Plug it in by USB. In the commands below, change `PORT` to yours: `COM5` or similar on Windows, `/dev/ttyACM0` on Linux, `/dev/cu.usbmodem...` on macOS.

```
esptool --port PORT flash-id
```

It should say ESP32-S3 with 8 MB of flash. If the board isn't found, start it in its bootloader: unplug it, hold the BOOT button while you plug it in, then let go. The buttons are on the XIAO, under the Wio board.

## 3. Back it up

```
esptool --port PORT read-flash 0 ALL xiao-backup.bin
esptool --port PORT verify-flash 0 xiao-backup.bin
```

Keep the file somewhere private. It holds the board's keys and any Wi-Fi password stored on it.

## 4. Fill in your settings

1. Download this repository and open the `firmware` folder.
2. Copy `secrets.example.yaml` to `secrets.yaml`.
3. Put in your Wi-Fi name and password, a new key and a long password. The file says how to make the key.
4. Leave `tank_id: "0"` in `oil-tank-receiver.yaml` for now, so it can [find your sensor](find-your-sensor-id.md).

Never share `secrets.yaml` or a firmware file you have built. Both hold your Wi-Fi password.

## 5. Build and flash

In the `firmware` folder:

```
esphome run oil-tank-receiver.yaml
```

The first build downloads its tools and can take several minutes. Then choose the USB port. When it is done, the log appears. If the board doesn't start by itself, unplug it and plug it back in.

Near the top of the log, check that `sx126x` is listed with no "failed" beside it.

## Updating later

Run the same command and choose the network option. The board doesn't have to be plugged into the computer.

## With the ESPHome Device Builder in Home Assistant

It works there too. Copy `oil-tank-receiver.yaml`, `oil_decode.h` and the whole `components` folder into Home Assistant's `esphome` folder, and add the four entries from `secrets.example.yaml` to its secrets. If your Device Builder is newer than 2026.12.2 and the build fails, use the command line with the version above.

## Going back

Put your backup back:

```
esptool --port PORT write-flash 0 xiao-backup.bin
```

If you have no backup, Meshtastic can be put back with its own [web flasher](https://meshtastic.org/docs/getting-started/flashing-firmware/esp32/), but your old settings and keys are gone.
