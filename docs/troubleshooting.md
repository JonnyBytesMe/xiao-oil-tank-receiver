# Troubleshooting

## What has been tested

| What | Result |
|---|---|
| This board hearing a real Apollo Ultrasonic Standard | 3 of 4 hourly signals in one morning, with a small test program and the same radio settings. The antenna was not a 433 MHz one. A USB radio stick beside it heard all 4 |
| The decoder | Reads those captured signals correctly, and passes its [test](../firmware/test/test_decode.cpp) |
| This ESPHome firmware | Builds with ESPHome 2026.12.2. An earlier build with the same radio settings runs on the board and shows up in Home Assistant, but has not read a live sensor yet |
| Finder mode | Finds the right ID in the captured signals. Not tried live |

If you try it, please open an issue and say which sensor you have and whether it worked.

## Nothing is heard

Work through these in order. The sensor sends only about once an hour, so wait at least two hours after each change.

1. **Is the radio listening?** *Radio packets* should keep going up. If it stays at 0, look at the start of the log for an `sx126x` error, and check that the two boards are pressed fully together.
2. **Is the antenna right?** It must be a 433 MHz antenna, on the Wio board and not on the XIAO. SMA and RP-SMA don't make contact with each other.
3. **Is it too noisy?** *Radio noise floor* was about -116 dBm in the test that worked. If yours is much nearer to zero, move the receiver away from computers, screens, USB 3 leads, chargers and LED lights.
4. **Is it too far away?** Thick walls and metal matter more than distance. Try it by a window on the tank's side of the house.
5. **Is the ID right?** Set `tank_id: "0"` and [look for it again](find-your-sensor-id.md). It changes if the sensor is re-paired.
6. **Is the sensor working?** The gauge that came with it should still show a level. Dunraven's [FAQ](https://dunravensystems.com/apollo-ultrasonic-faq-page/) explains its warning signs.
7. **Is it the right sensor?** See the [table](../README.md#will-it-work-with-my-sensor).

## The reading is wrong

- **Right after a delivery:** Dunraven says the sensor can't measure when the oil is within 100 to 120 mm of it. It should come right as the oil goes down.
- **A sudden odd value:** the message has no checksum, so a damaged one can slip through now and then. Wait for the next one.
- **Always wrong:** ribs, pipes or a tilted sensor can reflect the sound. See the same FAQ.

## It won't build

- Check that you have ESPHome 2026.12.2: `esphome version`.
- On Windows, keep the folder's path short and without spaces, such as `C:\esphome\oil`.
- `Could not find file` or `sx126x` errors usually mean that `oil_decode.h` or the `components` folder isn't beside the YAML file.

## Other ways to do it

- **A USB radio stick (RTL-SDR) with [rtl_433](https://github.com/merbanan/rtl_433).** The most reliable, and it reads every sensor in the table. It needs a computer that stays on.
- **A LILYGO LoRa32 433 MHz board with [OpenMQTTGateway](https://github.com/1technophile/OpenMQTTGateway).** It is made for 433 MHz and has ready-made firmware (`lilygo-rtl_433-fsk`) with rtl_433's decoders. People in the [Home Assistant forum](https://community.home-assistant.io/t/oil-tank-level-monitor-watchman-sonic-rtl-433-integration-for-rf-sensors-or-level-sensors/223986?page=4) use it for an Apollo sensor. If you are buying a board only for this, it is the easier choice. It needs an MQTT broker.

This project is for people who already have the XIAO and Wio-SX1262 kit, or who want it in ESPHome without MQTT.
