# mmWave Radar Detector

A wireless 24 GHz mmWave motion tracker. A small battery-powered **radar node** detects up to 3 moving people and sends their positions over Wi-Fi to a separate **display unit**, which draws them as blips on a radar-style screen.

**Built by James Ngo**, Computer Engineering student at the University of Houston. Project started **October 31, 2026**. This project brings my software and hardware skills together: embedded C++ firmware, binary protocol parsing, wireless networking, circuit and power design, and 3D-printed enclosures, all in one working device.

This README is a build log written as a step-by-step guide, so you can follow along and build one yourself. Steps are added as I finish them.

---

## Table of Contents

1. [How It Works](#how-it-works)
2. [Build Progress](#build-progress)
3. [Step 1: Choosing the Parts](#step-1-choosing-the-parts)
4. [Step 2: Setting Up the Software](#step-2-setting-up-the-software)
5. [Step 3: Testing the XIAO with Blink](#step-3-testing-the-xiao-with-blink)
6. [Step 4: Wiring the Radar](#step-4-wiring-the-radar)
7. [Step 5: Reading Radar Data](#step-5-reading-radar-data)
8. [Understanding the Radar Data](#understanding-the-radar-data)
9. [What's Next](#whats-next)
10. [Repo Structure](#repo-structure)
11. [Safety Notes](#safety-notes)
12. [Acknowledgments](#acknowledgments)

---

## How It Works

```
 ┌──────────────┐  UART 256000 baud  ┌────────────────┐   Wi-Fi (UDP)   ┌────────────────┐
 │    RD-03D    │ ─────────────────► │ XIAO ESP32-S3  │ ──────────────► │  Display unit  │
 │ 24 GHz radar │   target frames    │ parse + filter │  target list    │ radar screen + │
 └──────────────┘                    └────────────────┘                 │ proximity beep │
                                                                        └────────────────┘
        └─────────── Radar node ──────────┘                               (built later)
```

1. The **RD-03D radar** sends out 24 GHz radio waves and measures the reflections. Its onboard chip works out the **X/Y position and speed** of up to 3 moving targets.
2. About 10 times a second it sends a **30-byte data frame** over a serial (UART) connection.
3. The **XIAO ESP32-S3** reads each frame, decodes the targets, and (in a later phase) sends them over Wi-Fi.
4. The **display unit** draws the targets on screen and beeps faster as someone gets closer.

Splitting the radar from the screen means the radar node can be placed anywhere, like a doorway or a hallway, while you watch from somewhere else.

---

## Build Progress

| Step | Description | Status |
|---|---|---|
| 0 | Project started: research and planning | ✅ Done (Oct 31, 2026) |
| 1 | Choose and order the radar-side parts | ✅ Done (Dec 10, 2026) |
| 2 | Install Arduino IDE and ESP32 support | ✅ Done (Dec 10, 2026) |
| 3 | Test the XIAO with Blink | ✅ Done (Dec 15, 2026) |
| 4 | Wire the radar to the XIAO | ✅ Done (Dec 15, 2026) |
| 5 | Read live radar data over USB | ✅ Done (Dec 15, 2026) |
| 6 | Display unit (Arduino GIGA R1 WiFi + Display Shield) | ⏳ Parts ordered (Dec 14, 2026) |
| 7 | Wireless link between the radar and display units | ⬜ Sketches added, waiting on the GIGA |
| 8 | Battery power for both units | ⏳ Parts ordered (Dec 15, 2026) |
| — | Enclosure, testing | ⬜ Later |

<p align="center">
  <img src="docs/images/radar-bench-test.jpg" alt="XIAO ESP32-S3 on a breadboard wired to an RD-03D radar standing on its edge" width="450">
  <br>
  <em>Radar bench test working (Dec 15, 2026): XIAO ESP32-S3 on the breadboard, RD-03D radar standing on edge with its antenna side facing the room.</em>
</p>

Detailed dated notes are in [`docs/build-log.md`](docs/build-log.md).

---

## Step 1: Choosing the Parts

**Goal:** buy only what's needed to prove the radar works before spending money on the display and power parts.

The display unit is the most expensive part of the project, so I'm starting with the radar node by itself. If the radar doesn't perform the way I want, I've only spent about $40.

### Parts ordered

| Part | Price | Why this part |
|---|---|---|
| **Ai-Thinker RD-03D** 24 GHz radar | $14.99 | Tracks up to 3 targets with X/Y position and speed, about 8 m rated range. It does the radar signal processing on its own chip and just sends coordinates. |
| **Seeed Studio XIAO ESP32S3** (pre-soldered) | $17.99 | Tiny, has Wi-Fi, and has a built-in LiPo battery charger, so the radar node can run on a small battery later. Pre-soldered pins plug straight into a breadboard. |
| Jumper wire pack (M-M, M-F, F-F) | $6.28 | Connecting everything on the breadboard. |

**Already had:** a full-size breadboard and a USB-C to USB-C cable.

### Lessons from shopping

The ESP32 family has a lot of similar-looking boards. These are **not** the same as the XIAO ESP32**S3**:

| Board | Why it's the wrong pick here |
|---|---|
| XIAO ESP32**C3** | Different chip with a different pin mapping. Looks almost identical, so check the model printed on the metal shield. |
| ESP32-S3 DevKitC-1 | Right chip, but about twice the size and no built-in battery charger. |
| ESP-WROOM-32 dev board | The original, older ESP32 chip. |
| XIAO ESP32S3 **Sense** | Would work, but adds a camera board that isn't needed. |

Also check that:
- The XIAO comes with its **u.FL antenna** (a flexible black patch on a thin cable). The S3 has no built-in antenna, so Wi-Fi barely works without it.
- The RD-03D comes with its **connector cable**. Its socket is small, so standard jumper wires don't fit it directly. **Mine arrived with no cable.** The socket is a 4-pin, 1.25 mm pitch connector (Molex PicoBlade compatible, sold on Amazon as "JST 1.25mm 4P"). I bought a kit of 1.25 mm 4-pin pigtails with bare wire on the other end and pushed those ends into the breadboard. Avoid 2.0 mm/Grove and JST-GH cables: they look similar but don't fit.

**About USB cables:** some USB-C cables only carry power, and you can't upload code with those. A cable that can drive a monitor (USB-C on both ends) definitely carries data.

---

## Step 2: Setting Up the Software

**Goal:** be able to compile code for the XIAO before the hardware arrives.

1. Download and install **Arduino IDE 2** from [arduino.cc/en/software](https://www.arduino.cc/en/software).
2. Add ESP32 support:
   - Open **Tools → Board → Boards Manager**.
   - Search **esp32** and install **esp32 by Espressif Systems** (version 3.x). It's a large download.
   - If it doesn't show up, go to **File → Preferences**, paste this into *Additional boards manager URLs*, and search again:
     ```
     https://espressif.github.io/arduino-esp32/package_esp32_index.json
     ```
3. Select the board: **Tools → Board → esp32 → XIAO_ESP32S3**.
4. Set **Tools → USB CDC On Boot → Enabled**.
   *Why:* the XIAO has no separate USB-to-serial chip. This setting makes `Serial.print()` go out over the USB-C port so the Serial Monitor can see it.
5. Open `firmware/radar_serial_test/radar_serial_test.ino` and click **Verify** (✓).
   *Why:* if it says "Done compiling," the toolchain is installed correctly, even with no board plugged in.

> **Arduino folder rule:** a sketch's `.ino` file must be inside a folder with the same name (`radar_serial_test/radar_serial_test.ino`). Otherwise the IDE asks to move it.

---

## Step 3: Testing the XIAO with Blink

**Goal:** confirm that uploading works before adding any wiring.

1. Plug the XIAO into your computer with the USB-C cable. Nothing else connected.
2. Choose the port under **Tools → Port**.
3. Open **File → Examples → 01.Basics → Blink** and click **Upload** (→).
4. The small orange LED next to the USB port should blink.

If uploading fails:
- Try a different USB cable first.
- Hold the **B** (boot) button, tap **R** (reset), release **B**, then upload again.

Testing the board alone first means that if something goes wrong later, you know the problem is in the wiring or code, not the board or cable.

---

## Step 4: Wiring the Radar

**Goal:** connect the radar to the XIAO, powered from USB.

| RD-03D | XIAO ESP32-S3 | Notes |
|---|---|---|
| 5V | 5V | Powered from the USB port during testing |
| GND | GND | All parts must share ground |
| TX | D0 (GPIO1) | Radar *sends* → XIAO *receives* |
| RX | D1 (GPIO2) | XIAO *sends* → radar *receives* |

Why it's wired this way:
- **TX goes to RX.** One device's transmit pin connects to the other's receive pin, in both directions.
- **The radar needs 5 V,** but its data pins use 3.3 V, so they're safe to connect directly to the XIAO.
- **Don't use D6/D7.** On the XIAO those pins (GPIO43/44) belong to the USB serial port.

### My cable's wire colors

The pigtail colors are random, so I matched each wire to the labels printed next to the radar's socket. On my cable, **red is not power and black is not ground**:

| Wire | Radar pin | XIAO pin |
|---|---|---|
| Green | 5V | 5V |
| Yellow | GND | GND |
| Black | TX | D0 |
| Red | RX | D1 |

Always check your own cable against the board's labels, and unplug USB whenever you change wiring.

Full pin notes are in [`docs/wiring.md`](docs/wiring.md).

---

## Step 5: Reading Radar Data

**Goal:** see live target coordinates in the Serial Monitor.

1. Upload `firmware/radar_serial_test/radar_serial_test.ino`.
2. Open **Tools → Serial Monitor** and set it to **115200 baud**.
3. You should see target lines about 4 times a second, plus a status line every 2 seconds:
   ```
   Multi-target mode enabled.
   T1: x= -320 y= 1840 v=  12 | T2: -- | T3: --
   [status] bytes=6012 frames=200 bad=0
   ```
4. Walk in front of the radar:
   - Moving **left and right** changes the sign of **X**.
   - Walking **away** makes **Y** increase.
   - `--` means that target slot is empty.

### My results (Dec 15, 2026)

It worked on the first upload. First readings, sitting about 30 cm from the radar:
```
T1: x=   77 y=  325 v=   0 | T2: -- | T3: --
T1: x=   71 y=  321 v=  17 | T2: -- | T3: --
T1: x=   68 y=  264 v=  17 | T2: -- | T3: --
```
Walking straight away, Y climbed to about 3000 (3 m), matching the real distance.

### Troubleshooting

| What you see | Likely cause | Fix |
|---|---|---|
| `No bytes from radar` | TX/RX swapped, no power, or no shared ground | Swap the two data wires; check 5V and GND |
| `Bytes arriving but no valid frames` | Wrong baud rate | Must be 256000 |
| `bad=` count keeps climbing | Loose wire or electrical noise | Reseat the jumper wires |
| Targets disappear when I stand still | Normal behavior | The RD-03D only detects motion |

---

## Understanding the Radar Data

This is what the test sketch is doing under the hood.

### Frame format

Every frame is 30 bytes:

```
Byte:  0  1  2  3 | 4 ........ 11 | 12 ....... 19 | 20 ....... 27 | 28 29
       AA FF 03 00| Target 1 (8B) | Target 2 (8B) | Target 3 (8B) | 55 CC
       └─ header ─┘                                                └tail┘
```

Each 8-byte target holds four 16-bit values, sent **low byte first** (little-endian):

| Bytes | Value | Unit |
|---|---|---|
| 0–1 | X position | mm |
| 2–3 | Y position | mm |
| 4–5 | Speed | cm/s |
| 6–7 | Distance resolution | mm |

A target that is all zeros means "no target in this slot."

### The unusual sign bit

Most systems use two's complement for negative numbers. The RD-03D doesn't. **Bit 15 = 1 means positive**, and **bit 15 = 0 means negative**:

```cpp
uint16_t raw = lo | (hi << 8);          // combine two bytes (little-endian)
if (raw & 0x8000) value =  raw & 0x7FFF; // bit 15 set   -> positive
else              value = -raw;          // bit 15 clear -> negative
```

Example: bytes `40 81` → `raw = 0x8140` → bit 15 is set → **+320 mm**.

### Finding frames in a byte stream

Serial data is just a continuous stream of bytes, so the code has to find where each frame starts. It uses a small **state machine**:

1. **Searching:** look for the header `AA FF 03 00`, one byte at a time. If a byte doesn't match, start over.
2. **Collecting:** once the header is found, read the next 26 bytes.
3. **Checking:** if the last two bytes are `55 CC`, the frame is valid and gets decoded. If not, it's counted as `bad` and the search starts again.

This way the code recovers by itself if it starts listening in the middle of a frame or a byte gets corrupted.

### Multi-target mode

On startup the sketch sends three short configuration commands (enable config → multi-target mode → end config) so the radar tracks up to 3 people instead of just 1.

---

## What's Next

Planned upcoming phases (each gets its own step-by-step section when I get there):

- **Display unit:** a screen that draws targets as radar blips, plus a buzzer that beeps faster as someone gets closer.
- **Wireless link:** send targets from the XIAO to the display over Wi-Fi (UDP).
- **Battery power:** LiPo batteries, USB-C chargers and boost converters so both units are portable.
- **Enclosure:** 3D-printed cases, with a thin, metal-free window in front of the radar.
- **Testing:** measure detection range, accuracy, and battery life.

---

## Repo Structure

```
mmwave-radar-detector/
├── README.md                  this build guide
├── LICENSE
├── docs/
│   ├── parts.md               parts ordered and still needed
│   ├── wiring.md              pin connections
│   ├── images/                build photos
│   └── build-log.md           dated progress notes
├── firmware/
│   ├── radar_serial_test/
│   │   └── radar_serial_test.ino   Step 5: print radar targets over USB
│   ├── rd03d_xiao_s3_sender/
│   │   └── rd03d_xiao_s3_sender.ino   radar node: sends targets over Wi-Fi
│   └── rd03d_giga_receiver/
│       └── rd03d_giga_receiver.ino    display unit: radar screen + buzzer
├── hardware/                  wiring diagrams, schematics (later)
└── enclosure/                 CAD / STL files (later)
```

---

## Safety Notes

- **RF:** the RD-03D is a low-power consumer radar module. Don't modify it to increase its output.
- **Batteries (later phases):** LiPo cells can catch fire if shorted, punctured, or wired backwards. Use protected charger modules and don't leave first charges unattended.
- **Privacy:** this device can detect motion through thin walls. Only use it in your own space or with people's permission.

---

## License

MIT. See [LICENSE](LICENSE).

---

## Acknowledgments

A lot of the knowledge and help for this project came from **Sudo_solder** and their GitHub project **Arduino-ESP32-Radarproject**, an RD-03D + XIAO ESP32-S3 radar with a wireless display. Their design, firmware and documentation showed me how the RD-03D's data protocol works, how to split the radar and display into two wireless units, and how to power everything from batteries. The radar test sketch in this repo builds on their code, which is shared under the MIT License.
