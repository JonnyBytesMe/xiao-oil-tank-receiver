# Find your sensor's ID

Every sensor sends an ID, a number from 1 to 65535. The receiver needs it, because a neighbour's tank may be in range and the message has no other check in it.

The ID isn't printed on the sensor. There are two ways to find it.

## With this receiver

1. Flash it with `tank_id: "0"`. That is finder mode, and it is how the file comes.
2. Put the receiver close to the tank, away from computers and other electronics. The sensor sends only about once an hour, so leave it for two or three hours.
3. Look at **Sensor heard** on the device's page in Home Assistant, or at the log:

   ```
   Sensor heard: ID 12345, air gap 87 cm, -104 dBm
   ```

4. Check that it is yours. The air gap is the distance from the sensor down to the oil, so compare it with a dipstick or a tape measure. If more than one ID turns up, the strongest one (the number nearest to zero) is usually the nearest.
5. Put the ID in `oil-tank-receiver.yaml`, such as `tank_id: "12345"`, and run `esphome run oil-tank-receiver.yaml` again. **Air gap** then starts to fill in.

Finder mode picked the right sensor out of recordings of real signals, and gave no false IDs in the 15,000 bursts of noise around them. It hasn't been tried live yet. If nothing turns up, use the other way.

## With a USB radio stick

If you have an RTL-SDR stick, [rtl_433](https://github.com/merbanan/rtl_433) hears the sensor from further away:

```
rtl_433 -f 433.92M -R 81 -F json
```

Leave it running for an hour or two. It prints a line like this:

```
{"model" : "Oil-SonicStd", "id" : 12345, "flags" : 96, "alarm" : 0, "depth_cm" : 87}
```

Use the `id` as it stands. Without `-F json`, rtl_433 shows the ID in hexadecimal instead, such as `3039`. This turns it into the number you need:

```
python -c "print(int('3039', 16))"
```

If rtl_433 gives a different `model`, this receiver can't read your sensor. See the [table of sensors](../README.md#will-it-work-with-my-sensor).

## Don't re-pair the sensor

Holding the magnet, or the gauge, to the sensor pairs it again and **changes its ID**. If you ever do that, find the new ID and flash again.
