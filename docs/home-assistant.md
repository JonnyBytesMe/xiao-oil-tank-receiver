# Home Assistant

## Add the receiver

1. Go to **Settings > Devices & services**. Home Assistant normally finds the receiver by itself and shows it as **Oil Tank Receiver**. If not, choose **Add integration > ESPHome** and type its address.
2. Paste the `api_key` from your `secrets.yaml` when it asks for the encryption key.

More about this: [ESPHome integration](https://www.home-assistant.io/integrations/esphome/).

## What you get

| Entity | What it means |
|---|---|
| Air gap | Distance from the sensor down to the oil, in cm. It goes **down** when the tank is filled |
| Last seen | When the sensor was last heard. Watch this one |
| Sensor heard | Finder mode only: the last sensor heard, with its ID |
| Tank signal | How strong the last message was |
| Frames since start | Messages heard since the receiver started. About one an hour |
| Alarm bit | The sensor's own leak or theft alarm |
| Flags | Raw status number from the sensor |
| Radio packets, Radio noise level, Radio noise floor | Show that the radio is listening. Nearly all of the packets are noise |
| Wi-Fi signal, Uptime, Restart | The usual ESPHome ones |

After a restart, Air gap shows the last reading that was saved until a new one arrives.

## Turn it into depth and litres

Measure the **inside height** of the tank, from the sensor's mounting to the bottom, and find its capacity on the maker's plate. Put your own numbers in the first two lines.

### Tank with straight sides

Add to `configuration.yaml`:

```yaml
template:
  - sensor:
      - name: Oil volume
        unique_id: oil_tank_volume
        unit_of_measurement: L
        device_class: volume_storage
        state_class: measurement
        availability: "{{ has_value('sensor.oil_tank_receiver_air_gap') }}"
        state: >
          {% set height_cm = 120 %}
          {% set capacity_l = 1000 %}
          {% set gap = states('sensor.oil_tank_receiver_air_gap') | float %}
          {% set depth = [[height_cm - gap, 0] | max, height_cm] | min %}
          {{ (depth / height_cm * capacity_l) | round(0) }}
```

### Round tank lying on its side

A centimetre near the middle holds far more than a centimetre near the bottom, so use this instead. The capacity is the brim-full one.

```yaml
template:
  - sensor:
      - name: Oil volume
        unique_id: oil_tank_volume
        unit_of_measurement: L
        device_class: volume_storage
        state_class: measurement
        availability: "{{ has_value('sensor.oil_tank_receiver_air_gap') }}"
        state: >
          {% set diameter_cm = 120 %}
          {% set capacity_l = 1000 %}
          {% set r = diameter_cm / 2 %}
          {% set gap = states('sensor.oil_tank_receiver_air_gap') | float %}
          {% set h = [[diameter_cm - gap, 0] | max, diameter_cm] | min %}
          {% set area = r * r * acos((r - h) / r) - (r - h) * sqrt(2 * r * h - h * h) %}
          {{ (area / (pi * r * r) * capacity_l) | round(0) }}
```

Restart Home Assistant, or reload template entities. You can also make the same thing without YAML under **Settings > Devices & services > Helpers > Template**. See [Template](https://www.home-assistant.io/integrations/template/).

### Check it against real oil

- Dip the tank and compare. If the depth is off by the same amount each time, change the height.
- A delivery is the best test. Note the air gap before and after, and compare the change with the litres on the docket.
- One centimetre can be 10 litres or more, so look at use over a week, not over an hour.

## Know when it goes quiet

A silent receiver looks the same as a tank that isn't being used. This warns you after six hours without a message:

```yaml
automation:
  - alias: Oil tank receiver has gone quiet
    triggers:
      - trigger: time_pattern
        hours: "/1"
    conditions:
      - condition: template
        value_template: >
          {% set seen = states('sensor.oil_tank_receiver_last_seen') | as_datetime %}
          {{ seen is none or now() - seen > timedelta(hours=6) }}
    actions:
      - action: persistent_notification.create
        data:
          notification_id: oil_tank_quiet
          message: Nothing heard from the oil tank sensor for over six hours.
```

If your entity names are different, change them to match the ones on the device's page.
