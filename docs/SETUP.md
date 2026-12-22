# Build and setup

This is a source distribution of LumiStrip v2 with the original Windows sender. If your board already works, you can keep using it. Publishing this repository requires no firmware update.

## Power checklist

- Use a completely disconnected, empty batten as a mechanical enclosure only. Keep mains circuits, the old driver and the original lamp wiring out of the low-voltage project. Never connect the ESP32 or strip to household AC.
- Read the voltage and current specifications of **your strip**. The WS2811 name and LED density alone do not establish its voltage or power demand. Match the supply voltage to the load. Never apply 12 V to the board’s USB, 5 V or GPIO connections.
- The prototype used a 5 V, 2 A adapter and a reused mouse cable. That adapter rating is not a measured load. Size the adapter, wiring, connectors and protection for the strip’s maximum demand plus the controller. Use a known current-rated cable if the rating is unknown. The brightness cap is not a current limiter.
- With all power disconnected, plan a separate strip power feed from a suitable supply. Keep LED current out of the development board. Share a signal ground between controller and strip. Avoid feeding two power sources into the board at once. Insulate connections and secure the cable mechanically.
- The firmware uses **GPIO4** for data to the strip's **DIN** end, following the printed arrows. Match the data voltage to the strip specifications. For 5 V logic, a 74AHCT125 buffer and a 300–500 Ω series resistor near DIN are common choices. Verify the wiring on your board revision and strip before connecting power.

Reference guides for 5 V addressable LEDs include Adafruit’s [power notes](https://learn.adafruit.com/adafruit-neopixel-uberguide/powering-neopixels) and [signal and wiring practices](https://learn.adafruit.com/adafruit-neopixel-uberguide/best-practices). Check your specific strip's data sheet.

## Firmware

1. For the reference build, use an ESP32-C3 Super Mini with 4 MB flash. Install Arduino IDE 2 and the **esp32** board package from Espressif Systems, version **3.3.7**. If needed, use the [board manager index](https://espressif.github.io/arduino-esp32/package_esp32_index.json).
2. Install **Adafruit NeoPixel 1.15.4** and **NimBLE-Arduino 2.3.7** in Library Manager.
3. In `firmware/LumiStrip`, make a copy of `Secrets.example.h` called `Secrets.h`. In the local copy, put a unique 8–63 character setup passphrase between the empty quotes. Use simple printable characters without quotes or backslashes. This temporary hotspot passphrase is separate from home Wi-Fi. Never upload the copy or a compiled binary containing it. GitHub's web uploader can include files ignored by Git.
4. Open `firmware/LumiStrip/LumiStrip.ino`. Select **ESP32C3 Dev Module**, **4 MB**, **DIO**, **40 MHz flash**, **Huge APP (3 MB, No OTA)** and **USB CDC On Boot Enabled**.
5. With the LED power disconnected and the board isolated from external power, connect a USB data cable for programming. Choose the correct port, verify the sketch and upload. Release BOOT and reset. After programming, disconnect the computer before reconnecting the intended supply.

Equivalent compile command from the repository root, after the required packages and local header are installed

```sh
arduino-cli compile --fqbn esp32:esp32:esp32c3:CDCOnBoot=cdc,FlashSize=4M,PartitionScheme=huge_app,FlashMode=dio,FlashFreq=40 firmware/LumiStrip
```

## First connection

1. Join **LumiStrip-Setup** using the local setup passphrase. Stay connected if the phone warns that there is no internet. Open `http://192.168.4.1/` while on that hotspot.
2. Use **Set up** to enter a private 2.4 GHz Wi-Fi network. The board stores the details locally and restarts.
3. Reconnect your phone to that home network and open `http://lumistrip.local/`. If the name fails, use the address that LumiVU displays or check your router's device list.
4. In **Strip settings**, set **Addressable groups** to the total number of independently controlled groups on your actual strip, from 1 to 300. With 60 physical LEDs in one metre, a three-LED group design has 20 groups per metre. A one-LED design has 60. Count the groups across the installed length.
5. The default power state is off. Apply settings, select a mood and start at low brightness. Check the colour order using solid red, green and blue. Reverse the direction if necessary. Settings save after a short delay.

If Wi-Fi needs to be reset, hold BOOT on the already running board for about seven seconds, then release it. This clears the saved network. A short press opens a 90-second Bluetooth advertising window. The local web interface and UDP have no login. Keep them on a trusted network without internet port forwarding.

## Spotify on Windows

1. Extract the folder first. On Windows 10 or 11 with the .NET Framework 4.x compiler available, run `Windows/Rebuild.cmd`. It builds `Windows/LumiVU.exe` from the included C# source.
2. Run LumiVU and play a song in **Spotify Desktop** on the default playback device of this PC. Keep the PC and ESP32 on the same LAN. The audio must play on this PC, even if you use a phone as a remote.
3. Leave the address on **Auto** and click **Find**. If discovery fails, type the board’s IPv4 address and click **Find** again. Check that the network allows devices to communicate.
4. Open **Music** in the board's web interface. Choose **VU meter** or **Mirror** and turn the light on. If necessary, adjust **Gain** in LumiVU. Leave the sender running during music sync.
5. If Spotify is silent in the meter, check the Windows playback device and app output. The optional all-desktop setting can help distinguish a Spotify session issue from a network issue. If only the Windows bar moves, check private-network firewall permissions and UDP port 4211.

## Development

- The preview in `web/index.html` is standalone. After editing it, run `python3 web/embed.py` (or `py web/embed.py` on Windows) from the project root. The generator switches on board mode and writes `Page.h`. Recompile and upload to update the board.
- Run `python3 tools/check.py` on Linux or macOS. The runner checks web source parity, builds a small local configuration example with a dummy secret outside the project, exercises the rendering engine, and sends test packets to a loopback-only receiver. If Node is available, it checks the browser script syntax. If both Mono and its C# compiler are installed with WinForms, it also sends packets from the C# test.
- Tap **Sword** and **Start round** to play Quick Draw. Keep the batten still. Tap the screen when it turns green. Optional motion input depends on browser permissions and a compatible secure context and Bluetooth connection.

## Dependencies

The versions below match the source kit. Firmware source and dependency notices are included for rebuilding. The program binaries and local credentials are intentionally omitted.

- [Arduino ESP32 3.3.7](https://github.com/espressif/arduino-esp32/tree/3.3.7)
- [ESP-IDF 5.5.2](https://github.com/espressif/esp-idf/tree/v5.5.2)
- [Adafruit NeoPixel 1.15.4](https://github.com/adafruit/Adafruit_NeoPixel/tree/1.15.4)
- [NimBLE-Arduino 2.3.7](https://github.com/h2zero/NimBLE-Arduino/tree/2.3.7)
- [Windows Core Audio peak meter](https://learn.microsoft.com/en-us/windows/win32/api/endpointvolume/nn-endpointvolume-iaudiometerinformation)
- [Third-party notices](../Licences)
