/*
 * radar_serial_test.ino: Phase 1 bench test
 *
 * Reads target frames from an RD-03D radar over UART and prints each
 * target's position and speed to the Serial Monitor. No Wi-Fi yet.
 *
 * Board:   Seeed XIAO ESP32S3  (Tools -> USB CDC On Boot: Enabled)
 * Monitor: 115200 baud
 *
 * Wiring:
 *   RD-03D TX  -> D0 (GPIO1)  UART1 RX
 *   RD-03D RX  -> D1 (GPIO2)  UART1 TX
 *   RD-03D 5V  -> 5V
 *   RD-03D GND -> GND
 *   Don't use D6/D7 (GPIO43/44). Those pins are the USB serial port.
 *
 * Frame format (30 bytes, about 10 per second):
 *   AA FF 03 00 | target1 (8B) | target2 (8B) | target3 (8B) | 55 CC
 *   Each target: X mm, Y mm, speed cm/s, resolution mm (16-bit, little-endian)
 *   An all-zero target slot means "no target".
 */

#include <Arduino.h>

// ---- Pins and settings ----
#define RADAR_RX_PIN      1        // D0: receives from the radar's TX
#define RADAR_TX_PIN      2        // D1: sends to the radar's RX
#define RADAR_BAUD        256000
#define MAX_TARGETS       3
#define PRINT_INTERVAL_MS 250      // how often to print targets
#define MIN_DIST_MM       100.0f   // ignore readings closer than this
#define MAX_DIST_MM       8000.0f  // ignore readings farther than this

// ---- Radar commands: switch the module to multi-target mode ----
static const uint8_t CMD_ENABLE_CONFIG[] = {0xFD,0xFC,0xFB,0xFA,0x04,0x00,0xFF,0x00,0x01,0x00,0x04,0x03,0x02,0x01};
static const uint8_t CMD_MULTI_TARGET[]  = {0xFD,0xFC,0xFB,0xFA,0x02,0x00,0x90,0x00,0x04,0x03,0x02,0x01};
static const uint8_t CMD_END_CONFIG[]    = {0xFD,0xFC,0xFB,0xFA,0x02,0x00,0xFE,0x00,0x04,0x03,0x02,0x01};

static const uint8_t FRAME_HEADER[4] = {0xAA, 0xFF, 0x03, 0x00};
#define PAYLOAD_LEN 26   // 3 targets x 8 bytes + 2-byte tail (55 CC)

struct Target {
  int16_t x_mm;
  int16_t y_mm;
  int16_t speed_cms;
  bool    valid;
};

HardwareSerial RadarSerial(1);   // UART1
Target   targets[MAX_TARGETS];
uint32_t frameCount = 0;
uint32_t badFrames  = 0;
uint32_t byteCount  = 0;

// ---- Decode one 16-bit value ----
// Unusual sign convention: bit 15 = 1 means POSITIVE, bit 15 = 0 means NEGATIVE.
int16_t decodeVal(uint8_t lo, uint8_t hi) {
  uint16_t raw = (uint16_t)lo | ((uint16_t)hi << 8);   // little-endian
  if (raw & 0x8000) return  (int16_t)(raw & 0x7FFF);
  else              return -(int16_t)(raw);
}

// ---- Turn a 26-byte payload into targets ----
void parseFrame(const uint8_t *payload) {
  for (int i = 0; i < MAX_TARGETS; i++) {
    const uint8_t *b = payload + i * 8;

    bool empty = true;
    for (int j = 0; j < 8; j++) if (b[j]) { empty = false; break; }
    if (empty) { targets[i] = {0, 0, 0, false}; continue; }

    int16_t x   = decodeVal(b[0], b[1]);
    int16_t y   = decodeVal(b[2], b[3]);
    int16_t spd = decodeVal(b[4], b[5]);
    float dist  = sqrtf((float)x * x + (float)y * y);

    if (dist > MIN_DIST_MM && dist <= MAX_DIST_MM) targets[i] = {x, y, spd, true};
    else                                           targets[i] = {0, 0, 0, false};
  }
  frameCount++;
}

// ---- State machine: find the header, collect the payload, check the tail ----
uint8_t payload[PAYLOAD_LEN];
uint8_t payloadIdx = 0;
uint8_t headerIdx  = 0;
bool    inFrame    = false;

void readRadar() {
  while (RadarSerial.available()) {
    uint8_t c = RadarSerial.read();
    byteCount++;

    if (!inFrame) {
      if (c == FRAME_HEADER[headerIdx]) {
        headerIdx++;
        if (headerIdx == 4) { headerIdx = 0; inFrame = true; payloadIdx = 0; }
      } else {
        headerIdx = (c == FRAME_HEADER[0]) ? 1 : 0;   // resync
      }
    } else {
      payload[payloadIdx++] = c;
      if (payloadIdx == PAYLOAD_LEN) {
        inFrame = false;
        payloadIdx = 0;
        if (payload[24] == 0x55 && payload[25] == 0xCC) parseFrame(payload);
        else                                            badFrames++;
      }
    }
  }
}

// ---- Send one config command and throw away the reply ----
void sendCommand(const uint8_t *cmd, size_t len) {
  RadarSerial.write(cmd, len);
  delay(200);
  while (RadarSerial.available()) RadarSerial.read();
}

void enableMultiTarget() {
  sendCommand(CMD_ENABLE_CONFIG, sizeof(CMD_ENABLE_CONFIG));
  sendCommand(CMD_MULTI_TARGET,  sizeof(CMD_MULTI_TARGET));
  sendCommand(CMD_END_CONFIG,    sizeof(CMD_END_CONFIG));
  Serial.println("Multi-target mode enabled.");
}

// ---- Print one line, e.g. "T1: x=-320 y=1840 v=12 | T2: -- | T3: --" ----
void printTargets() {
  for (int i = 0; i < MAX_TARGETS; i++) {
    Serial.printf("T%d: ", i + 1);
    if (targets[i].valid) {
      Serial.printf("x=%5d y=%5d v=%4d", targets[i].x_mm, targets[i].y_mm, targets[i].speed_cms);
    } else {
      Serial.print("--");
    }
    if (i < MAX_TARGETS - 1) Serial.print(" | ");
  }
  Serial.println();
}

void setup() {
  Serial.begin(115200);
  delay(1000);   // give the USB serial port time to connect
  Serial.println("\nRD-03D serial test (XIAO ESP32S3)");

  RadarSerial.begin(RADAR_BAUD, SERIAL_8N1, RADAR_RX_PIN, RADAR_TX_PIN);
  delay(300);
  enableMultiTarget();
}

void loop() {
  readRadar();

  static uint32_t lastPrintMs = 0;
  if (millis() - lastPrintMs >= PRINT_INTERVAL_MS) {
    lastPrintMs = millis();
    printTargets();
  }

  // Health check every 2 s: are bytes and frames arriving?
  static uint32_t lastStatusMs = 0;
  static uint32_t lastFrames   = 0;
  if (millis() - lastStatusMs >= 2000) {
    lastStatusMs = millis();
    Serial.printf("[status] bytes=%lu frames=%lu bad=%lu\n",
                  (unsigned long)byteCount, (unsigned long)frameCount, (unsigned long)badFrames);
    if (byteCount == 0)                   Serial.println("  No bytes from radar: check power, GND, and swap TX/RX.");
    else if (frameCount == lastFrames)    Serial.println("  Bytes arriving but no valid frames: check baud rate (256000).");
    lastFrames = frameCount;
  }
}
