# Wiring

## Phase 1: RD-03D → XIAO ESP32-S3 (USB powered)

| RD-03D | My wire | XIAO ESP32-S3 | Notes |
|---|---|---|---|
| 5V | Green | 5V | 5V pin is powered from USB during bench testing |
| GND | Yellow | GND | |
| TX | Black | D0 (GPIO1) | UART1 RX |
| RX | Red | D1 (GPIO2) | UART1 TX |

Wire colors are from my 1.25 mm pigtail cable and are random. Check yours against the labels printed next to the radar's socket.

- Baud rate: **256000**
- Don't use D6/D7 (GPIO43/44). Those pins are the USB serial port.
- TX goes to RX. If no bytes come in, swap the two data wires first.
- Plug in the u.FL antenna before using Wi-Fi (not needed for Phase 1).

_Later phases: add the display, buzzer and power wiring here._
