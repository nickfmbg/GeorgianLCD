// =====================================================================
//  GeorgianText.h - shared helpers for GeorgianLCD and GeorgianGFX:
//  UTF-8 decoding and access to the 5x8 Georgian font.
//  https://github.com/nickfmbg/GeorgianLCD           MIT license
// =====================================================================
#pragma once
#include <Arduino.h>
#include "GeorgianFont.h"

namespace georgian {

// Decodes one UTF-8 character and advances s. Returns its Unicode code point
// (0xFFFD for broken UTF-8).
inline uint32_t nextCodepoint(const char *&s) {
  uint8_t c = (uint8_t)*s++;
  if (c < 0x80) return c;
  uint32_t cp; int extra;
  if ((c & 0xE0) == 0xC0)      { cp = c & 0x1F; extra = 1; }
  else if ((c & 0xF0) == 0xE0) { cp = c & 0x0F; extra = 2; }
  else if ((c & 0xF8) == 0xF0) { cp = c & 0x07; extra = 3; }
  else return 0xFFFD;
  while (extra-- && (*s & 0xC0) == 0x80) cp = (cp << 6) | ((uint8_t)*s++ & 0x3F);
  return cp;
}

// Georgian letter index (ა = 0 .. ჰ = 32) for a code point, or -1.
// Mtavruli capitals (Ა Ბ Გ ...) use the same letters.
inline int8_t letterOf(uint32_t cp) {
  if (cp >= GEO_FIRST_CP && cp < GEO_FIRST_CP + GEO_COUNT) return (int8_t)(cp - GEO_FIRST_CP);
  if (cp >= GEO_MTAVRULI_CP && cp < GEO_MTAVRULI_CP + GEO_COUNT) return (int8_t)(cp - GEO_MTAVRULI_CP);
  return -1;
}

// Number of characters (= screen cells) in a UTF-8 string
inline uint8_t length(const char *s) {
  uint8_t n = 0;
  while (*s) { nextCodepoint(s); n++; }
  return n;
}

// Latin key for Georgian letter n (ა -> 'a', შ -> 'S' ...)
inline char latin(uint8_t n) { return n < GEO_COUNT ? (char)pgm_read_byte(&GEO_LATIN[n]) : '?'; }

// 8-row bitmap of Georgian letter n (row 0 = top, bit 4 = leftmost pixel)
inline void bitmap(uint8_t n, uint8_t out[8]) {
  if (n < GEO_COUNT) memcpy_P(out, GEO_FONT[n], 8);
  else memset(out, 0, 8);
}

}  // namespace georgian
