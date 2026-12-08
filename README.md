# GeorgianLCD: ქართული ტექსტი Arduino LCD-ზე

**Georgian (Mkhedruli) text on HD44780 character LCDs (16x2, 20x4, ...) for Arduino, ESP32 and ESP8266.**

![16x2 LCD showing გამარჯობა!](docs/hello.png)

```cpp
ka.print(0, 0, "გამარჯობა!");
ka.update();
```

* Plain **UTF-8** strings: type Georgian straight into your sketch.
* Works **on top of the LCD library you already use**: `LiquidCrystal_I2C`, `LiquidCrystal`, `hd44780`, and anything else with `createChar()`, `setCursor()` and `write()`.
* Any size: 16x2, 16x4, 20x2, 20x4.
* Only rewrites cells that changed, so it's fast enough for live values.
* Your own icons can sit next to Georgian text.
* Uno / Nano / Mega, ESP32, ESP8266, RP2040, and any board with an HD44780 library.

---

## The one rule: 8 letters per screen

An HD44780 LCD has no Georgian in its ROM. It has only **8 programmable characters**. GeorgianLCD keeps a screen buffer, and on every `update()` it loads **exactly the Georgian letters currently on the screen** into those 8 slots.

So **one screen can show at most 8 *different* Georgian letters** (repeats are free). If a screen needs more, the extra letters are shown as their **Georgian-keyboard Latin key** (ყ → `y`, შ → `S`, ჩ → `C` ...), so the text is still readable and never shows garbage.

| Fits ✅ | Too many ❌ |
|---|---|
| `გამარჯობა!` (გ ა მ რ ჯ ო ბ = 7) | `საქართველო გამარჯობა` (13 different) |
| `მიწისძვრა!` (მ ი წ ს ძ ვ რ ა = 8) | |

**Tip:** choose short words, and put numbers and units in ASCII (`23°C`, `5 min`). `update()` returns `false` and `missing()` tells you how many letters didn't fit. The [online glyph editor](https://nickfmbg.github.io/GeorgianLCD/) has a live LCD preview that applies the same rule.

## Install

* **Arduino IDE:** *Tools → Manage Libraries…*, search **GeorgianLCD**, click *Install*.
* **arduino-cli:** `arduino-cli lib install GeorgianLCD`
* **PlatformIO:** `lib_deps = https://github.com/nickfmbg/GeorgianLCD.git`

The examples also need **LiquidCrystal I2C** (by Frank de Brabander) from the Library Manager.

## Quick start (I2C backpack)

```cpp
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <GeorgianLCD.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);            // your normal LCD object
GeorgianLCD<LiquidCrystal_I2C> ka(lcd, 16, 2); // Georgian on top of it

void setup() {
  lcd.init();
  lcd.backlight();
  ka.begin();

  ka.center(0, "გამარჯობა!");
  ka.center(1, "Arduino LCD");
  ka.update();                                 // nothing shows until update()
}

void loop() {}
```

With a directly wired LCD, use `LiquidCrystal lcd(12, 11, 5, 4, 3, 2);` and `GeorgianLCD<LiquidCrystal> ka(lcd, 16, 2);`. See [examples/HelloWorld_Parallel](examples/HelloWorld_Parallel).

## API

Everything is drawn into a buffer first. **`update()` sends it to the LCD.**

| Function | What it does |
|---|---|
| `GeorgianLCD<LCD> ka(lcd, cols, rows)` | wrap your LCD object |
| `ka.begin()` | call once, after `lcd.init()` / `lcd.begin()` |
| `ka.print(col, row, "ტექსტი")` | print UTF-8 text, returns cells used |
| `ka.printf(col, row, "%d°C", t)` | printf-style (no `%f` on AVR boards, use `dtostrf`) |
| `ka.center(row, "...")` | centered text |
| `ka.printRight(endCol, row, "...")` | right-aligned, ending at `endCol` |
| `ka.clear()` / `ka.clearRow(row)` | clear the buffer / one row |
| `ka.show("line 1", "line 2")` | clear + print + update in one call |
| `ka.update()` | write changes to the LCD; `false` if some letters didn't fit |
| `ka.missing()` | how many letters fell back to Latin in the last `update()` |
| `ka.invalidate()` | full redraw next time (call it after `lcd.clear()`) |
| `ka.addGlyph(id, bitmap, fallback)` | your own 5x8 icon, id 0..7 |
| `ka.put(col, row, code)` | raw cell: ASCII byte, `georgian::LETTER + n`, or `georgian::GLYPH + id` |
| `georgian::length("...")` | number of screen cells a UTF-8 string takes |

Capital **Mtavruli** letters (Ა Ბ Გ…) are drawn with the same glyphs, `°` uses the LCD's own degree sign, and other non-Georgian Unicode characters show as `?`.

### Icons next to Georgian

```cpp
const uint8_t HEART[8] = {0x00, 0x0A, 0x1F, 0x1F, 0x0E, 0x04, 0x00, 0x00};
ka.addGlyph(0, HEART, '<');                 // '<' if it ever doesn't fit
ka.print(0, 0, "მიყვარს");
ka.put(8, 0, georgian::GLYPH + 0);
ka.update();
```

Georgian letters get the slots first, then your glyphs.

### Saving RAM

The buffer is sized for 20x4 by default (240 bytes). On an Uno with a 16x2 you can shrink it:

```cpp
#define GEORGIAN_LCD_MAX_CELLS 32
#include <GeorgianLCD.h>
```

## The font

![All 33 letters with their Latin keys](docs/font.png)

All 33 Mkhedruli letters (ა–ჰ), hand-tuned for the 5×8 pixel cell. Run [examples/FontTest](examples/FontTest) to see them on your LCD.

**Improve a letter:** open the **[online glyph editor](https://nickfmbg.github.io/GeorgianLCD/)** (or [`extras/glyph-editor.html`](extras/glyph-editor.html) offline), click pixels, type text to preview the LCD, press **Copy C code**, and paste it over `GEO_FONT` in [`src/GeorgianFont.h`](src/GeorgianFont.h). Pull requests with better letters are welcome!

## Troubleshooting

| Problem | Fix |
|---|---|
| Blank screen, backlight on | turn the blue contrast pot on the back; try address `0x3F` |
| Only boxes on row 1 | contrast pot, or `lcd.init()` / `lcd.begin()` missing |
| Some letters show as Latin | more than 8 different letters on screen: shorten the text |
| Garbage after `lcd.clear()` | call `ka.invalidate()` after using the LCD directly |
| Georgian shows as `?` | save the sketch as UTF-8 (the Arduino IDE does by default) |

---

## ქართულად

**GeorgianLCD** ჩვეულებრივ 16x2 / 20x4 LCD ეკრანზე ქართულ ასოებს აჩენს. Arduino-ს, ESP32-ს და ESP8266-ს ყველა ჩვეულებრივ LCD ბიბლიოთეკასთან ერთად მუშაობს.

* ტექსტი პირდაპირ ქართულად იწერება: `ka.print(0, 0, "გამარჯობა!");`, მერე `ka.update();`
* **მთავარი წესი:** ეკრანს მხოლოდ 8 საკუთარი სიმბოლო აქვს, ამიტომ ერთ ეკრანზე მაქსიმუმ **8 სხვადასხვა ქართული ასო** ეტევა. ერთი და იგივე ასოს გამეორება არაფერს ხარჯავს. ზედმეტი ასო ლათინური კლავიშით გამოჩნდება (ყ → y, შ → S), ასე რომ ტექსტი არ ფუჭდება.
* მოკლე სიტყვები აირჩიე, ხოლო რიცხვები და ერთეულები ლათინურად დაწერე (`23°C`).
* ასო თუ არ მოგწონს, გახსენი [ონლაინ რედაქტორი](https://nickfmbg.github.io/GeorgianLCD/) და პიქსელებზე დაჭერით გადახატე.

## License

MIT. See [LICENSE](LICENSE).
