# Case

A small wall-hung case for the Seeed Studio XIAO ESP32S3 & Wio-SX1262 kit, with a screw-on antenna on top and USB-C at the bottom. 71 x 25 x 40 mm without the antenna. One screw closes it, and it hangs on one wall screw.

![Exploded view](images/exploded.png)

## Files

| Folder | What it holds |
|---|---|
| `print/` | STL parts, and PrusaSlicer 3MF projects with the pause for the nut already in |
| `cad/` | STEP files, and the parametric source in `cad/source/` |
| `manual/` | Build manual (PDF) |
| `images/` | Pictures. All of them are renders |

There are two lids: **Lid** is marked 433 MHz, and **Lid Plain** isn't. They fit the same way.

## Printing

- PLA or PETG, no supports. The files lie the right way up already.
- First layer 0.20 mm, then 0.25 mm layers. The nut pocket and the pause are set out for that.
- Base: 3 walls, 20% infill. Lid: 5 walls, 100% infill.
- Pause before the layer at 21.45 mm. Drop the M3 nut flat into its pocket, then resume. In other slicers than PrusaSlicer, add the pause yourself.

About 31 g and 47 minutes on a Prusa MK4S, plus the pause.

## Building

Follow the build manual in `manual/`. The antenna connector needs a 6.35 mm thread at least 9.5 mm long, and a six-sided flange about 11 mm across the flats. Measure yours before you print.

## Thanks to

No one else's model is in these files. These helped to get the sizes right:

- Seeed Studio, for the [board drawings and 3D models](https://wiki.seeedstudio.com/xiao_esp32s3_getting_started/). The boards in the pictures are their models
- Seeed Studio, [3D casing for this kit](https://www.printables.com/model/1337566-3d-casing-for-xiao-esp32s3-wio-sx1262-meshtastic-l) (CC BY-SA), for the height of the two boards together
- Siretta, [U.FL to RP-SMA cable drawing](https://docs.rs-online.com/8f30/A700000015150624.pdf), and GCT, [CAB725RF drawing](https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/8636/CAB725RF.pdf), for the connector
- TEJTE, [SMA connector dimensions guide](https://tejte.com/blog/sma-connector-dimensions-cutouts-thread/), for the connector's hole

## Licence

[CC BY-NC 4.0](https://creativecommons.org/licenses/by-nc/4.0/), in [LICENSE](LICENSE). Credit JonnyBytesMe.
