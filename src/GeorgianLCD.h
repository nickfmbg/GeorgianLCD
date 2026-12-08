// =====================================================================
//  GeorgianLCD - Georgian (ქართული) text on HD44780 character LCDs
//  https://github.com/nickfmbg/GeorgianLCD           MIT license
//
//  HD44780 LCDs (16x2, 20x4, ...) have no Georgian letters and only
//  8 programmable characters. GeorgianLCD keeps a screen buffer, and on
//  every update() it loads exactly the Georgian letters that are on the
//  screen into those 8 slots. Letters that don't fit fall back to their
//  Georgian-keyboard Latin key (ყ -> y, შ -> S ...), so text never breaks.
//
//  Works on top of the LCD library you already use - anything with
//  createChar(), setCursor() and write():
//    LiquidCrystal, LiquidCrystal_I2C, hd44780, LCD_I2C, ...
//
//    LiquidCrystal_I2C lcd(0x27, 16, 2);
//    GeorgianLCD<LiquidCrystal_I2C> ka(lcd, 16, 2);
//
//    lcd.init(); lcd.backlight(); ka.begin();
//    ka.print(0, 0, "გამარჯობა!");
//    ka.update();
// =====================================================================
#pragma once
#include <Arduino.h>
#include <stdarg.h>
#include "GeorgianFont.h"

#ifndef GEORGIAN_LCD_MAX_CELLS
#define GEORGIAN_LCD_MAX_CELLS 80   // 20x4. Define smaller before #include to save RAM.
#endif

namespace georgian {

// Cell codes stored in the screen buffer
const uint16_t LETTER = 0x100;   // 0x100 + n  = Georgian letter n (ა = 0 .. ჰ = 32)
const uint16_t GLYPH  = 0x200;   // 0x200 + id = your own glyph from addGlyph()

// Decodes one UTF-8 character and advances s. Returns a cell code:
// ASCII stays ASCII, Georgian becomes LETTER + n, anything else '?'.
inline uint16_t nextCode(const char *&s) {
  uint8_t c = (uint8_t)*s++;
  if (c < 0x80) return c;
  uint32_t cp; int extra;
  if ((c & 0xE0) == 0xC0)      { cp = c & 0x1F; extra = 1; }
  else if ((c & 0xF0) == 0xE0) { cp = c & 0x0F; extra = 2; }
  else if ((c & 0xF8) == 0xF0) { cp = c & 0x07; extra = 3; }
  else return '?';
  while (extra-- && (*s & 0xC0) == 0x80) cp = (cp << 6) | ((uint8_t)*s++ & 0x3F);
  if (cp >= GEO_FIRST_CP && cp < GEO_FIRST_CP + GEO_COUNT) return LETTER + (cp - GEO_FIRST_CP);
  if (cp >= GEO_MTAVRULI_CP && cp < GEO_MTAVRULI_CP + GEO_COUNT) return LETTER + (cp - GEO_MTAVRULI_CP);
  if (cp == 0x2026) return '.';                                  // …
  if (cp == 0x00B0) return 0xDF;                                 // ° (in the LCD ROM)
  return '?';
}

// Number of screen cells a UTF-8 string takes
inline uint8_t length(const char *s) {
  uint8_t n = 0;
  while (*s) { nextCode(s); n++; }
  return n;
}

// Latin key for Georgian letter n (ა -> 'a', შ -> 'S' ...)
inline char latin(uint8_t n) { return n < GEO_COUNT ? (char)pgm_read_byte(&GEO_LATIN[n]) : '?'; }

// 8-row bitmap of Georgian letter n
inline void bitmap(uint8_t n, uint8_t out[8]) {
  if (n < GEO_COUNT) memcpy_P(out, GEO_FONT[n], 8);
  else memset(out, 0, 8);
}

}  // namespace georgian

template <class LCD>
class GeorgianLCD {
 public:
  GeorgianLCD(LCD &lcd, uint8_t cols = 16, uint8_t rows = 2) : _lcd(lcd) {
    if ((uint16_t)cols * rows > GEORGIAN_LCD_MAX_CELLS) rows = GEORGIAN_LCD_MAX_CELLS / cols;
    _cols = cols; _rows = rows;
  }

  // Call once after your LCD library's begin()/init().
  void begin() {
    for (uint8_t i = 0; i < 8; i++) _slot[i] = 0xFFFF;
    clear();
    invalidate();
  }

  // ---------------- writing to the screen buffer ----------------
  // Nothing appears on the LCD until you call update().

  void clear() { for (uint16_t i = 0; i < cells(); i++) _fb[i] = ' '; }

  // Prints UTF-8 text (Georgian + ASCII) at col,row. Returns the cells used.
  uint8_t print(uint8_t col, uint8_t row, const char *utf8) {
    uint8_t n = 0;
    while (*utf8 && col < _cols) { put(col++, row, georgian::nextCode(utf8)); n++; }
    return n;
  }
  uint8_t print(uint8_t col, uint8_t row, const String &s) { return print(col, row, s.c_str()); }

  // printf-style, e.g. ka.printf(0, 1, "ტემპ: %d°C", t);
  void printf(uint8_t col, uint8_t row, const char *fmt, ...) {
    char b[96];
    va_list ap; va_start(ap, fmt); vsnprintf(b, sizeof(b), fmt, ap); va_end(ap);
    print(col, row, b);
  }

  // Centered on a row, or right-aligned so the text ends at column endCol.
  void center(uint8_t row, const char *utf8) {
    uint8_t n = georgian::length(utf8); if (n > _cols) n = _cols;
    print((_cols - n) / 2, row, utf8);
  }
  void printRight(uint8_t endCol, uint8_t row, const char *utf8) {
    int c = (int)endCol + 1 - georgian::length(utf8);
    print(c < 0 ? 0 : c, row, utf8);
  }

  // Clears one row (or part of it) in the buffer.
  void clearRow(uint8_t row, uint8_t from = 0, uint8_t to = 255) {
    for (uint8_t c = from; c < _cols && c <= to; c++) put(c, row, ' ');
  }

  // Puts a raw cell code: ASCII / LCD-ROM byte (< 0x100), georgian::LETTER + n,
  // or georgian::GLYPH + id for your own glyphs.
  void put(uint8_t col, uint8_t row, uint16_t code) {
    if (col < _cols && row < _rows) _fb[row * _cols + col] = code;
  }
  uint16_t get(uint8_t col, uint8_t row) const {
    return (col < _cols && row < _rows) ? _fb[row * _cols + col] : ' ';
  }

  // Your own 5x8 glyph (icons, arrows...), id 0..7. It shares the 8 slots
  // with Georgian letters (Georgian letters get priority). If it doesn't fit,
  // `fallback` is shown instead. Use it with put(col, row, georgian::GLYPH + id).
  void addGlyph(uint8_t id, const uint8_t bitmap[8], char fallback = '*') {
    if (id >= 8) return;
    memcpy(_user[id], bitmap, 8);
    _userFallback[id] = fallback;
    for (uint8_t s = 0; s < 8; s++) if (_slot[s] == georgian::GLYPH + id) _slot[s] = 0xFFFF;  // reload
  }

  // ---------------- sending to the LCD ----------------

  // Writes only the cells that changed. Returns true if every Georgian letter
  // (and glyph) on the screen fit into the 8 slots.
  bool update() {
    // 1) the custom characters this screen needs: Georgian letters first
    //    (in reading order), then your glyphs, at most 8
    uint16_t need[8]; uint8_t nNeed = 0;
    _missing = 0;
    const uint16_t kinds[2] = {georgian::LETTER, georgian::GLYPH};
    for (uint16_t kind : kinds)
      for (uint16_t i = 0; i < cells(); i++) {
        uint16_t v = _fb[i];
        if ((v & 0xFF00) != kind) continue;
        bool have = false;
        for (uint8_t k = 0; k < nNeed; k++) if (need[k] == v) { have = true; break; }
        if (have) continue;
        if (nNeed < 8) need[nNeed++] = v; else _missing++;
      }

    // 2) give them slots, keeping glyphs that are already loaded
    int8_t slotOf[8]; bool used[8] = {false, false, false, false, false, false, false, false};
    for (uint8_t k = 0; k < nNeed; k++) {
      slotOf[k] = -1;
      for (uint8_t s = 0; s < 8; s++) if (_slot[s] == need[k]) { slotOf[k] = s; used[s] = true; break; }
    }
    for (uint8_t k = 0; k < nNeed; k++) {
      if (slotOf[k] >= 0) continue;
      for (uint8_t s = 0; s < 8; s++) if (!used[s]) {
        used[s] = true; slotOf[k] = s; _slot[s] = need[k];
        uint8_t g[8]; glyphOf(need[k], g);
        _lcd.createChar(s, g);
        break;
      }
    }

    // 3) write the cells that changed
    for (uint8_t r = 0; r < _rows; r++) {
      int16_t cursor = -1;
      for (uint8_t c = 0; c < _cols; c++) {
        uint16_t v = _fb[r * _cols + c];
        uint8_t b;
        if (v < 0x100) b = (uint8_t)v;
        else {
          b = fallbackOf(v);
          for (uint8_t k = 0; k < nNeed; k++) if (need[k] == v) { b = slotOf[k]; break; }
        }
        uint8_t &shown = _shown[r * _cols + c];
        if (b == shown && _valid) { cursor = -1; continue; }
        if (cursor != c) _lcd.setCursor(c, r);
        _lcd.write(b);
        shown = b;
        cursor = c + 1;
      }
    }
    _valid = true;
    return _missing == 0;
  }

  // Forces a full redraw on the next update(), e.g. after lcd.clear() or
  // after you wrote to the LCD directly.
  void invalidate() { _valid = false; for (uint8_t i = 0; i < 8; i++) _slot[i] = 0xFFFF; }

  // How many different letters/glyphs fell back to Latin in the last update()
  uint8_t missing() const { return _missing; }

  uint8_t cols() const { return _cols; }
  uint8_t rows() const { return _rows; }
  LCD &lcd() { return _lcd; }

  // Helpers for a quick one-liner: clear, print one or two lines, update.
  bool show(const char *line1, const char *line2 = nullptr) {
    clear(); print(0, 0, line1); if (line2 && _rows > 1) print(0, 1, line2);
    return update();
  }

 private:
  LCD &_lcd;
  uint8_t _cols, _rows;
  uint16_t _fb[GEORGIAN_LCD_MAX_CELLS];
  uint8_t _shown[GEORGIAN_LCD_MAX_CELLS];
  uint16_t _slot[8];
  uint8_t _user[8][8];
  char _userFallback[8] = {'*', '*', '*', '*', '*', '*', '*', '*'};
  uint8_t _missing = 0;
  bool _valid = false;

  uint16_t cells() const { return (uint16_t)_cols * _rows; }

  void glyphOf(uint16_t v, uint8_t g[8]) {
    uint8_t k = v & 0xFF;
    if ((v & 0xFF00) == georgian::LETTER) georgian::bitmap(k, g);
    else if ((v & 0xFF00) == georgian::GLYPH && k < 8) memcpy(g, _user[k], 8);
    else memset(g, 0, 8);
  }
  char fallbackOf(uint16_t v) const {
    uint8_t k = v & 0xFF;
    if ((v & 0xFF00) == georgian::LETTER) return georgian::latin(k);
    if ((v & 0xFF00) == georgian::GLYPH && k < 8) return _userFallback[k];
    return '?';
  }
};
