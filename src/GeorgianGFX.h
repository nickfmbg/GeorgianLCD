// =====================================================================
//  GeorgianGFX - Georgian (ქართული) text on OLED / TFT graphic displays
//  Part of the GeorgianLCD library     https://github.com/nickfmbg/GeorgianLCD
//
//  Draws UTF-8 text (Georgian + ASCII) on any display with drawChar() and
//  fillRect(): every Adafruit GFX display (SSD1306, SH1106, SSD1351,
//  ST7735, ST7789, ILI9341 ...) and TFT_eSPI. Unlike character LCDs there
//  is no 8-letter limit: any amount of Georgian text, with word wrap.
//
//    Adafruit_SSD1306 oled(128, 64, &Wire, -1);
//    GeorgianGFX<Adafruit_SSD1306> ka(oled);
//
//    oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
//    oled.clearDisplay();
//    ka.setTextColor(SSD1306_WHITE);
//    ka.setTextSize(2);
//    ka.printAt(0, 0, "გამარჯობა!");
//    oled.display();
//
//  Georgian letters use the library's 5x8 font, ASCII uses the display's
//  built-in 5x7 font, both in the same 6x8 cell, scaled by setTextSize().
//  Keep the display on its built-in font (don't call setFont(&...)).
// =====================================================================
#pragma once
#include <Arduino.h>
#include <stdarg.h>
#include "GeorgianText.h"

template <class GFX>
class GeorgianGFX {
 public:
  explicit GeorgianGFX(GFX &display) : _d(display) {}

  // ---------------- text settings ----------------
  void setTextSize(uint8_t s) { _s = s ? s : 1; }
  // One colour = transparent background. Two colours = draws the background too
  // (use it to overwrite changing values without clearing the screen first).
  void setTextColor(uint16_t fg) { _fg = _bg = fg; }
  void setTextColor(uint16_t fg, uint16_t bg) { _fg = fg; _bg = bg; }
  void setTextWrap(bool on) { _wrap = on; }
  // Extra space between lines, in pixels at size 1 (scaled with the text size)
  void setLineSpacing(uint8_t px) { _gap = px; }

  void setCursor(int16_t x, int16_t y) { _x = x; _y = y; }
  int16_t getCursorX() const { return _x; }
  int16_t getCursorY() const { return _y; }

  uint8_t charWidth() const { return 6 * _s; }
  uint8_t lineHeight() const { return (8 + _gap) * _s; }
  // Width in pixels of a one-line UTF-8 string at the current size
  int16_t textWidth(const char *utf8) const { return georgian::length(utf8) * charWidth(); }

  // ---------------- printing ----------------
  // Prints at the cursor. Handles '\n' and wraps whole words at the screen edge.
  size_t print(const char *utf8) {
    size_t n = 0;
    while (*utf8) {
      if (*utf8 == '\n') { newline(); utf8++; continue; }
      if (*utf8 == '\r') { utf8++; continue; }
      if (*utf8 == ' ') {
        if (!(_wrap && _x == 0 && _wrapped)) { drawCode(' '); n++; }   // no space at the start of a wrapped line
        utf8++; continue;
      }
      // a word: measure it, move to the next line if it doesn't fit
      const char *w = utf8; uint8_t len = 0;
      while (*w && *w != ' ' && *w != '\n') { georgian::nextCodepoint(w); len++; }
      if (_wrap && _x > 0 && _x + len * charWidth() > (int16_t)_d.width()) { newline(); _wrapped = true; }
      while (utf8 < w) {
        if (_wrap && _x + charWidth() > (int16_t)_d.width() && _x > 0) { newline(); _wrapped = true; }   // very long word
        drawCode(georgian::nextCodepoint(utf8)); n++;
      }
    }
    return n;
  }
  size_t print(const String &s) { return print(s.c_str()); }
  size_t println(const char *utf8 = "") { size_t n = print(utf8); newline(); return n; }
  size_t println(const String &s) { return println(s.c_str()); }

  // printf-style, e.g. ka.printf("ტემპ: %d°C", t);  (no %f on AVR boards)
  size_t printf(const char *fmt, ...) {
    char b[128];
    va_list ap; va_start(ap, fmt); vsnprintf(b, sizeof(b), fmt, ap); va_end(ap);
    return print(b);
  }

  // Shortcuts: print at a position / centered horizontally on a line
  size_t printAt(int16_t x, int16_t y, const char *utf8) { setCursor(x, y); return print(utf8); }
  size_t center(int16_t y, const char *utf8) {
    int16_t x = ((int16_t)_d.width() - textWidth(utf8)) / 2;
    bool w = _wrap; _wrap = false;
    size_t n = printAt(x < 0 ? 0 : x, y, utf8);
    _wrap = w;
    return n;
  }

  // Draws one Georgian letter (0..32) at x,y with the current size and colour
  void drawLetter(int16_t x, int16_t y, uint8_t n) {
    uint8_t g[8]; georgian::bitmap(n, g);
    drawBitmap5x8(x, y, g);
  }

 private:
  GFX &_d;
  int16_t _x = 0, _y = 0;
  uint8_t _s = 1, _gap = 1;
  uint16_t _fg = 1, _bg = 1;   // 1 = "white" on monochrome OLEDs; set your own colours on TFTs
  bool _wrap = true, _wrapped = false;

  void newline() { _x = 0; _y += lineHeight(); _wrapped = false; }

  void drawCode(uint32_t cp) {
    int8_t n = georgian::letterOf(cp);
    if (n >= 0) drawLetter(_x, _y, n);
    else if (cp == 0x00B0) {                                  // °
      static const uint8_t DEG[8] = {0x0C, 0x12, 0x12, 0x0C, 0x00, 0x00, 0x00, 0x00};
      drawBitmap5x8(_x, _y, DEG);
    } else {
      char c = cp == 0x2026 ? '.' : (cp >= 0x20 && cp < 0x7F) ? (char)cp : '?';
      _d.drawChar(_x, _y, (unsigned char)c, _fg, _bg, _s);
    }
    _x += charWidth();
  }

  void drawBitmap5x8(int16_t x0, int16_t y0, const uint8_t g[8]) {
    if (_bg != _fg) _d.fillRect(x0, y0, 6 * _s, 8 * _s, _bg);
    for (uint8_t y = 0; y < 8; y++)
      for (uint8_t x = 0; x < 5; x++)
        if (g[y] & (0x10 >> x)) _d.fillRect(x0 + x * _s, y0 + y * _s, _s, _s, _fg);
  }
};
