// SPDX-License-Identifier: GPL-3.0-or-later
// Checks oil_decode.h with made-up signals. Run: g++ -std=c++17 -o test_decode test_decode.cpp && ./test_decode
#include "../oil_decode.h"
#include <cstdio>
#include <random>
#include <string>
static int fails = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); fails++; } } while (0)

static const uint16_t ID = 12345, HIGH_ID = 54321;  // made up; one starts with a 0 bit, one with a 1

// The chips on air: a run of 01, the start mark, then 32 Manchester bits
static std::string chips(uint32_t v) {
  std::string s;
  for (int i = 0; i < 10; i++) s += "01";
  s += (v >> 31) ? "11" : "1000";
  if (v >> 31) s.insert(s.size() - 2, "01");
  for (int b = 31; b >= 0; b--) s += (v >> b) & 1 ? "01" : "10";
  return s + std::string(64, '1');
}
static void pack(const std::string &s, size_t off, uint8_t *o, int n) {
  for (int i = 0; i < n; i++) { o[i] = 0; for (int k = 0; k < 8; k++) o[i] = o[i] << 1 | (s[off + i * 8 + k] == '1'); }
}
static bool run(uint32_t v, uint16_t want, oil::Frame &f, int skip = 12) {
  uint8_t p[14];
  pack(chips(v), skip, p, 14);
  return oil::decode(p, 14, want, f);
}
static uint32_t msg(uint16_t id, uint8_t flags, uint8_t depth) { return (uint32_t) id << 16 | flags << 8 | depth; }

int main() {
  oil::Frame f;
  for (uint16_t id : {ID, HIGH_ID}) {
    for (int skip = 12; skip <= 16; skip += 2) {  // the radio may lock at any even place in the run
      CHECK(run(msg(id, 0x60, 87), id, f, skip) && f.depth_cm == 87 && f.flags == 0x60 && !f.alarm && !f.binding);
      CHECK(run(msg(id, 0x60, 87), 0, f, skip) && f.id == id && f.depth_cm == 87);  // finder mode
    }
    CHECK(!run(msg(id, 0x60, 87), id + 1, f));                              // someone else's tank
    CHECK(run(msg(id, 0x68, 87), id, f) && f.alarm);
    CHECK(run(msg(id, 0x02, 0x20), id, f) && f.depth_cm == 288);            // ninth depth bit
    CHECK(!run(msg(id, 0x02, 0xFF), id, f));                                // 511 cm is not possible
    CHECK(!run(msg(id, 0x00, 0), id, f));                                   // 0 means no reading
    CHECK(run(msg(id, 0x01, 0x40), id, f) && f.binding);                    // being paired
    CHECK(!run(msg(id, 0x01, 0x40), 0, f));                                 // finder mode leaves pairing out
  }
  uint8_t p[14];
  CHECK(!oil::decode(p, 3, ID, f));
  std::mt19937 rng(1);
  int hits = 0;
  const int n = 20000000;
  for (int i = 0; i < n; i++) {
    for (int k = 0; k < 14; k++) p[k] = rng() >> 24;
    hits += oil::decode(p, 14, 0, f);
  }
  printf("random noise in finder mode: %d false hits in %d packets\n", hits, n);
  CHECK(hits <= 2);
  printf(fails ? "%d FAILED\n" : "all passed\n", fails);
  return fails != 0;
}
