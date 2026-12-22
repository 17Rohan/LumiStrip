# LumiStrip

**I turned an old four-foot LED batten into a Wi-Fi light that reacts to Spotify.** The ESP32-C3 inside the housing drives the LEDs and serves the controls directly to my phone. A Windows companion sends the music level over my home network.

![My four-foot batten held horizontally with the blue and cyan LEDs lit in the centre](docs/photos/handheld.webp)

[Build and setup](docs/SETUP.md) · [How the messages work](docs/PROTOCOL.md) · [20-second firmware simulation](docs/firmware-demo.mp4) · [Photo carousel](docs/build-story.pdf)

## The physical build

I stuck a WS2811 strip rated at 60 LEDs per metre along the face of a used batten and tucked the ESP32-C3 Super Mini inside. I reused a USB cable from an old mouse with a 5 V, 2 A wall adapter. The laptop only needs a network connection during normal operation.

<p align="center">
  <img src="docs/photos/batten.webp" height="350" alt="Unlit WS2811 strip attached along the original white batten">
  <img src="docs/photos/lit.webp" height="350" alt="The same batten standing upright, lit blue, cyan and violet">
</p>

*The photos show my physical prototype. The video uses the firmware renderer with an original demo track. It illustrates the effects independently of the physical LED count.*

**Power note** — The adapter rating describes this prototype. Check the actual strip voltage, maximum combined load and cable rating before building a copy. An old mouse cable has no guaranteed current rating. See the [power checklist](docs/SETUP.md#power-checklist).

## What it does

| Mode | On the strip |
| --- | --- |
| Moods | Sunset, Aurora, Ocean, Ember, Moonlight and Daylight. Select a preset, adjust brightness or choose a custom colour. |
| VU meter | A green, amber and red bar tracks playback volume. A white pixel marks the recent peak. |
| Mirror | The same signal expands from the centre towards both ends. |
| Quick Draw | A five-round reaction game. Wait for green, then tap the screen. The strip stays in place. |

## How the music gets to the LEDs

1. **LumiVU** uses Windows Core Audio to read the peak level of Spotify Desktop on the default output. An optional setting uses all desktop audio.
2. The C# app applies gain and scales the reading to one byte. Each UDP update has a five-byte payload, four ASCII bytes for `LVM1` and one for the level.
3. The C++ renderer on the ESP32 lights the selected pattern, smooths falling levels and holds the recent peak. Music mode fades to an idle glow when updates stop.

The audio stays on the PC. This is a volume visualiser, with no microphone, Spotify API key or frequency analysis. The browser controls and moods work with the PC turned off.

## What I learned from 20 LEDs

Initially, only 20 LEDs lit up. The firmware defaults to 20 **addressable groups**. A strip's physical LED density alone doesn't tell you how many groups you can control. I can adjust the group count in **Strip settings** from my phone without flashing the board again. The full strip and Spotify sync now work on the prototype.

## Try the controller

Download the project, extract it and open [web/index.html](web/index.html) locally in a browser. The preview has simulated levels. To control hardware, follow [the setup guide](docs/SETUP.md), then open the page hosted by the ESP32.

| Path | Contents |
| --- | --- |
| [firmware/LumiStrip](firmware/LumiStrip) | Arduino sketch, LED renderer, settings and embedded web page |
| [web](web) | Editable HTML, CSS and JavaScript, plus the page generator |
| [Windows](Windows) | LumiVU source and Windows build script |
| [tests](tests) | C++ renderer, UDP receiver and C# packet tests |
| [tools/check.py](tools/check.py) | Local test runner for the portable code |

## Rebuilding and testing

Before compiling the sketch, copy `Secrets.example.h` to `Secrets.h` beside it and choose a private setup passphrase. Keep the copy local. Home Wi-Fi details are entered on the ESP32. Use the controller on a trusted local network only. Control messages are unauthenticated.

Run `python3 tools/check.py` with Python 3.9+ and a C++17 compiler on Linux or macOS. The [developer notes](docs/SETUP.md#development) cover the Windows build and regenerating the embedded page.

Third-party notices are in [Licences](Licences). See [dependencies](docs/SETUP.md#dependencies) for the versions and source links. This is an independent hardware project.
