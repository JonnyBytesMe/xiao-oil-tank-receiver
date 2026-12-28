# XIAO oil tank receiver

Reads an Apollo Ultrasonic oil tank sensor by radio and sends the level to Home Assistant. It runs on Seeed Studio's XIAO ESP32S3 & Wio-SX1262 kit with ESPHome, and sits in a small 3D printed case with a screw-on antenna. No cloud, no MQTT broker, and nothing to change on the tank.

![The receiver hung on a wall](case/images/hung-on-a-wall.png)

## Read this first

- **Experimental.** A small test program on this board heard 3 of 4 signals from a real tank sensor in one morning. The ESPHome firmware here uses the same radio settings and builds without errors, but it has not read a live sensor yet. See [what has been tested](docs/troubleshooting.md#what-has-been-tested).
- **Not recommended or supported by any manufacturer.** Seeed Studio rates the Wio-SX1262 board for 862 to 930 MHz. This project makes it listen at 433.9 MHz, outside that range. Dunraven Systems, who make the Apollo sensor, have nothing to do with it either.
- **At your own risk.** Flashing replaces the firmware on the board, and using it this way may affect your warranty. Nobody here can promise that it works, or put right anything that goes wrong.
- **Not a safety device.** Don't make it your only warning of low oil, a leak or theft. Keep the gauge that came with the sensor, and dip the tank now and then.
- **It only listens.** Nothing in the firmware transmits at 433 MHz. Don't add that: the board and antenna aren't approved for it. The rules on receiving radio signals differ by country, so read only your own sensor.

## Will it work with my sensor?

Look for the name on the sensor or in its manual. The name in brackets is what [rtl_433](https://github.com/merbanan/rtl_433) calls it.

| Sensor | This receiver |
|---|---|
| Apollo Ultrasonic Standard, by Dunraven Systems (`Oil-SonicStd`) | Yes. This is the one it was made for |
| Tekelek TEK377E, the European version (`Oil-SonicStd`) | Should work: rtl_433 lists it with the same signal. Not tried |
| Apollo Visual | Maybe. rtl_433 says it may use the same signal. Not tried |
| Beckett Rocket TEK377A, the American version | No. Different frequency (915 MHz) and radio type |
| Apollo Ultrasonic Smart (`Oil-SonicSmart`) | No. Different message |
| Watchman Sonic, Sonic Plus and Sonic Advanced; Tekelek TEK608A | No. Different messages |

If yours is a "No", rtl_433 on a computer with a USB radio stick reads all of those. See [other ways to do it](docs/troubleshooting.md#other-ways-to-do-it).

## What you need

- Seeed Studio [XIAO ESP32S3 & Wio-SX1262 kit](https://www.seeedstudio.com/Wio-SX1262-with-XIAO-ESP32S3-p-5982.html)
- A 433 MHz antenna on a U.FL cable, and a 2.4 GHz antenna for Wi-Fi
- A USB-C data cable and a USB power supply
- Home Assistant, and a computer to flash the board from
- The [printed case](case/), one M3 x 16 screw and one M3 nut

The full list, with sizes, is in [hardware](docs/hardware.md).

## Steps

1. [Get the parts](docs/hardware.md)
2. [Print and build the case](case/), or leave it until the radio works
3. [Back up the board and flash it](docs/flashing.md)
4. [Find your sensor's ID](docs/find-your-sensor-id.md)
5. [Set up Home Assistant](docs/home-assistant.md), with litres if you want them
6. If something isn't right: [troubleshooting](docs/troubleshooting.md)

## How it works

The sensor on the tank measures the gap between itself and the oil, and sends it by radio about once an hour. The Wio-SX1262 listens for that signal. A small decoder, ported from rtl_433, checks the sensor's ID and reads the gap in centimetres. ESPHome passes it to Home Assistant, which works out the depth and the litres.

The gauge that came with the sensor keeps working as before.

## What's here

| Folder | What it holds |
|---|---|
| [firmware](firmware/) | ESPHome settings, the decoder and its test, and the changed radio component |
| [case](case/) | STL, 3MF, STEP, a build manual and pictures. Also on [Printables](https://www.printables.com/model/1980739) |
| [docs](docs/) | The guides linked above |

## Thanks to

- [rtl_433](https://github.com/merbanan/rtl_433), above all Christian W. Zuckschwerdt and David Woodhouse, who worked out this sensor's message. The decoder is a port of their `oil_standard.c` (GPL-2.0-or-later)
- [ESPHome](https://esphome.io/), and swoboda1337 for its [SX126x component](https://esphome.io/components/sx126x/), which this project changes in two places (GPLv3 and MIT)
- Seeed Studio, for the kit, its [guide](https://wiki.seeedstudio.com/wio_sx1262_with_xiao_esp32s3_kit/), the schematic and the board models that the case is built around
- [Home Assistant](https://www.home-assistant.io/)
- Everyone in the Home Assistant forum's [oil tank thread](https://community.home-assistant.io/t/oil-tank-level-monitor-watchman-sonic-rtl-433-integration-for-rf-sensors-or-level-sensors/223986), for showing which sensors can be read
- The sources for the case's sizes are listed in [case](case/README.md#thanks-to)

## Licences

- `firmware/`: GPL-3.0-or-later, because it builds on rtl_433 and ESPHome. See [firmware/LICENSE](firmware/LICENSE)
- `case/`, `docs/` and this page: [CC BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/). Share and change them with credit to JonnyBytesMe, but don't sell them. See [case/LICENSE](case/LICENSE)

Product names belong to their owners and are used only to say what works with what.
