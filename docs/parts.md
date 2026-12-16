# Parts

## Ordered (Phase 1, Dec 10, 2026)

| Part | Price | Notes |
|---|---|---|
| Seeed Studio XIAO ESP32S3 (Pre-Soldered) | $17.99 | Includes the flexible u.FL Wi-Fi antenna |
| Ai-Thinker RD-03D 24 GHz radar module | $14.99 | Arrived Dec 12 with no connector cable |
| Jumper wire pack (M-M, M-F, F-F) | $6.28 | |

## Ordered later

| Part | Date | Notes |
|---|---|---|
| Cermant JST 1.25mm 4-pin male/female pigtail wires (20 pairs, 100 mm) | Dec 12, 2026 | $9.99. Fits the RD-03D socket; bare ends push into the breadboard |
| Arduino GIGA Display Bundle (GIGA R1 WiFi + GIGA Display Shield) | Dec 14, 2026 | Display unit |

## Power, wiring and tools (ordered Dec 15, 2026)

| Part | Price | Why this one |
|---|---|---|
| Qimoo 1160100 3.7 V LiPo (rated 10000 mAh, JST PH 2.0) | $16.99 | Display battery. 1160100 is the size the original display case was designed around |
| AKZYTUE 602535 3.7 V 500 mAh LiPo with protection board | $8.99 | Radar battery. 25 mm wide to fit the narrow radar case (503759/603449 cells are too wide) |
| HiLetgo TP4056 USB-C charger, dual protection (3 pcs) | $5.99 | Display battery charger. 6-pad version (B+/B−/OUT+/OUT−) |
| Dorhea MT3608 boost converter (10 pcs) | $7.99 | Display side set to 7–7.5 V, radar side to 5 V. No USB port on the board, so nothing can backfeed the battery |
| mxuteuk MTS-101 mini toggle switch, 2-pin ON/OFF (8 pcs) | $7.66 | Display power switch, rated 6 A (the display side can draw ~1 A from the battery) |
| HiLetgo SS-12D00 slide switch (20 pcs) | $5.39 | Radar power switch, rated 0.5 A (enough for the XIAO + radar) |
| Haldzemo 1S–8S battery level indicator (5 pcs) | $9.99 | Bridge the **S1** pad for a single cell. Too long to fit inside the original cases |
| Passive buzzer module (5 pcs) | $6.99 | Proximity pings on the GIGA (must be passive) |
| TUOFENG 22 AWG silicone wire, red/black, 100 ft | $16.99 | Soldered power wiring |
| Ginsco heat-shrink tubing kit (580 pcs) | $7.99 | Insulating solder joints |
| 80 W adjustable soldering iron kit | $9.99 | Power wiring and heat-set inserts |
| AstroAI AM33D digital multimeter | $13.99 | Setting MT3608 voltages before connecting anything |

Radar-side battery charging: the 500 mAh cell charges through the XIAO's built-in charger (about 100 mA) instead of a TP4056, because the TP4056's 1 A charge current is too fast for such a small cell.

## Already have

- Full-size breadboard
- USB-C to USB-C cable (data capable)

## Still needed (enclosure stage)

Buy these after printing the cases and measuring the holes.

- [ ] M3 heat-set inserts and M3×10 screws
- [ ] 4 small magnets
