# Build Log

## 2026-10-31: Project started
- Started researching mmWave radar modules for detecting people and planning the build.

## 2026-12-10: Parts ordered
- Planned a two-unit design: a radar node (RD-03D + XIAO ESP32-S3) that sends targets over Wi-Fi to a separate display unit.
- Starting with the radar side only.
- Ordered the XIAO ESP32S3 (pre-soldered), RD-03D radar and jumper wires.
- Next: install Arduino IDE 2 and the esp32 board package, then confirm the test sketch compiles.

## 2026-12-10: Software set up
- Installed Arduino IDE 2 and the esp32 by Espressif board package.
- `radar_serial_test.ino` compiles for XIAO_ESP32S3 (8% flash, 6% RAM).

## 2026-12-12: Radar arrived, no cable
- The RD-03D came without its connector cable.
- Its socket is a 4-pin, 1.25 mm pitch (PicoBlade-compatible) connector, so I ordered 1.25 mm 4P pigtail cables with bare ends.

## 2026-12-14: Display parts ordered
- Ordered the Arduino GIGA Display Bundle (GIGA R1 WiFi + GIGA Display Shield) for the display unit.

## 2026-12-15: Radar bench test working
- XIAO ESP32S3 arrived. Uploaded Blink on COM3, then changed the delay to confirm my own code was running.
- Matched the cable's wire colors to the radar's printed labels: green = 5V, yellow = GND, black = TX, red = RX (colors don't follow the usual red/black convention).
- Wired the radar to the XIAO on the breadboard: TX → D0, RX → D1, 5V → 5V, GND → GND.
- Uploaded `radar_serial_test.ino`: live X/Y/speed data in Serial Monitor on the first try. Walking away, Y climbed to ~3000 mm (3 m).
- Next: set up the GIGA display when it arrives, then connect the two units over Wi-Fi.

<!-- Template for new entries:
## YYYY-MM-DD: Title
- What I did
- What worked / what broke
- Next step
-->
