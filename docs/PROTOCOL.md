# LumiStrip messages

The board exposes three local interfaces. LumiVU sends audio levels over UDP, the built-in web controller uses HTTP, and the optional Bluetooth controller uses the same settings in binary form. These interfaces assume a trusted local environment.

## UDP on port 4211

| Direction | ASCII header | Remaining bytes |
| --- | --- | --- |
| Discovery request | `LVM?` | `01` |
| Board reply | `LVM!` | version `01`, mode, power |
| Volume update | `LVM1` | One unsigned level from 0 to 255 |

An example reading of 182 has the five payload bytes `4C 56 4D 31 B6` in hexadecimal. The network headers are additional. The timer in [LumiVU.cs](../Windows/LumiVU.cs) targets a 32 ms interval. A received level updates the meter without switching the selected mode. The engine treats an input gap longer than 650 ms as an idle source.

## Browser and Bluetooth

- `GET /state` returns the 12 settings bytes followed by the smoothed input level and a flag indicating whether the sender is live.
- `POST /write` expects the header `X-Lumi: 1` and a `text/plain` body containing two or twelve bytes encoded as lowercase hexadecimal. Valid writes return HTTP 204.
- The Bluetooth control characteristic takes the raw bytes. The status characteristic exposes the same 14-byte state. Service and characteristic UUIDs are in [the sketch](../firmware/LumiStrip/LumiStrip.ino).

| Settings offset | Meaning |
| --- | --- |
| 0 | Message type 1 |
| 1 | Mode from 0 to 9 |
| 2, 3 | Brightness and animation speed, each 0–100 |
| 4 | Power, 0 or 1 |
| 5, 6 | Group count, little-endian, 1–300 |
| 7 | Colour order, 0–5 for RGB, GRB, BGR, RBG, GBR, BRG |
| 8, 9, 10 | Custom red, green and blue |
| 11 | Direction reversed, 0 or 1 |

Modes in numerical order are Sunset, Aurora, Ocean, Ember, Moonlight, Daylight, Solid, VU, Mirror and Blade. In Blade mode, a two-byte command with type 3 selects a cue. Cue values 0 through 5 are idle, wait, go, slash, hit and miss. See [Engine.h](../firmware/LumiStrip/Engine.h) for bounds and rendering logic.
