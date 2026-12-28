#pragma once
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Decoder for the Apollo Ultrasonic Standard oil tank sensor and its relatives.
// Ported from rtl_433, src/devices/oil_standard.c ("Oil Ultrasonic STANDARD FSK", protocol 81):
//   Copyright (C) 2017 Christian W. Zuckschwerdt <zany@triq.net>
//   based on code Copyright (C) 2015 David Woodhouse
//   GPL-2.0-or-later. https://github.com/merbanan/rtl_433
// Changed: works on fixed-length packets from an SX1262 instead of rtl_433's bit buffer.
//
// Manchester, 500 us chips: IIII IIII IIII IIII 0FFF L0OP DDDD DDDD
//   I = sensor ID, F = unknown flags, L = alarm, O = top bit of the depth, P = pairing, D = depth in cm
// There is no checksum, so match the ID.
#include <cstddef>
#include <cstdint>
namespace oil {
struct Frame {
  uint16_t id;
  uint8_t flags;  // as rtl_433 reports it: alarm and depth-high bits masked out
  bool alarm;
  bool binding;
  uint16_t depth_cm;
};
// want_id: the ID to accept, or 0 to accept any sensor (finder mode)
// data: packet bytes received after a 0x55 0x55 sync word (the sync eats part of the preamble, so it is put back here)
inline bool decode(const uint8_t *data, size_t len, uint16_t want_id, Frame &f) {
  uint8_t buf[2 + 16] = {0x55, 0x55};
  if (len > 16) len = 16;
  for (size_t i = 0; i < len; i++) buf[2 + i] = data[i];
  const int n = (int) (len + 2) * 8;
  auto chip = [&](int i) -> uint32_t { return (buf[i >> 3] >> (7 - (i & 7))) & 1; };
  for (int p = 0; p + 14 + 64 <= n; p++) {
    uint32_t pre = 0;
    for (int i = 0; i < 16; i++) pre = (pre << 1) | chip(p + i);
    if (pre != 0x555D && pre != 0x5562) continue;
    uint32_t v = 0;
    int b = 0;
    for (; b < 32; b++) {
      const int q = p + 14 + 2 * b;
      if (chip(q) == chip(q + 1)) break;
      v = (v << 1) | chip(q + 1);
    }
    if (b < 32 || (want_id != 0 && (v >> 16) != want_id)) continue;
    const uint8_t fl = v >> 8;
    const uint16_t depth = ((fl & 0x02) << 7) | (v & 0xFF);
    f = {(uint16_t) (v >> 16), (uint8_t) (fl & ~0x0A), (fl & 0x08) != 0, (fl & 0x01) != 0, depth};
    if (want_id == 0 && (f.binding || (fl & 0x84) != 0)) continue;  // finder mode: these two bits are always 0
    if (!f.binding && (depth == 0 || depth > 305)) continue;
    return true;
  }
  return false;
}
}  // namespace oil
