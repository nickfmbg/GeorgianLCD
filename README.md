# GeorgianLCD: ქართული ტექსტი Arduino ეკრანებზე

**Georgian (Mkhedruli) text for Arduino, ESP32 and ESP8266 displays:**
* **character LCDs** (16x2, 20x4, HD44780) with `GeorgianLCD`
* **OLED and TFT** graphic displays (SSD1306, SH1106, ST7735, ILI9341, TFT_eSPI...) with `GeorgianGFX`

![16x2 LCD showing გამარჯობა!](docs/hello.png)

![128x64 OLED showing Georgian text](docs/oled.png)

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

## Character LCDs: the one rule, 8 letters per screen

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

## OLED and TFT displays: `GeorgianGFX`

Graphic displays have no 8-letter limit: **any amount of Georgian text, with word wrap.** `GeorgianGFX` works with every display library built on **Adafruit GFX** (SSD1306, SH1106, SSD1351, ST7735, ST7789, ILI9341...) and with **TFT_eSPI**.

```cpp
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <GeorgianGFX.h>

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
GeorgianGFX<Adafruit_SSD1306> ka(oled);

void setup() {
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.clearDisplay();
  ka.setTextColor(SSD1306_WHITE);

  ka.setTextSize(2);
  ka.center(4, "გამარჯობა!");
  ka.setTextSize(1);
  ka.setCursor(0, 30);
  ka.print("ქართული ტექსტი ავტომატურად გადადის ახალ ხაზზე.");  // word wrap
  oled.display();
}
void loop() {}
```

Georgian letters use the library's 5×8 font, and ASCII uses the display's built-in font. Both sit in the same 6×8 cell, so they mix on one line and scale together with `setTextSize()`. At size 1 a 128-pixel-wide OLED fits 21 characters per line. Keep the display on its built-in font (don't call `setFont(&...)`).

| Function | What it does |
|---|---|
| `GeorgianGFX<Display> ka(display)` | wrap your display object (`Adafruit_SSD1306`, `Adafruit_ST7735`, `TFT_eSPI`, ...) |
| `ka.setTextSize(2)` | 1 = 6×8 px per character, 2 = 12×16, ... |
| `ka.setTextColor(fg)` | transparent background (OLED: `SSD1306_WHITE`) |
| `ka.setTextColor(fg, bg)` | also paints the background: overwrite live values without clearing |
| `ka.setCursor(x, y)` / `ka.print("...")` / `ka.println("...")` | print at the cursor, with `
` and word wrap |
| `ka.printAt(x, y, "...")` | print at a position |
| `ka.center(y, "...")` | horizontally centered |
| `ka.printf("%d°C", t)` | printf-style (no `%f` on AVR boards) |
| `ka.setTextWrap(false)` | turn word wrap off |
| `ka.setLineSpacing(px)` | extra space between lines (default 1, scaled with size) |
| `ka.textWidth("...")` / `ka.lineHeight()` | measure text in pixels |
| `ka.drawLetter(x, y, n)` | draw one Georgian letter (0 = ა ... 32 = ჰ) |

Nothing appears until you call your display's own `display()` (SSD1306, SH1106). TFTs draw immediately. On colour TFTs, pass real colours, for example `ka.setTextColor(ST77XX_WHITE, ST77XX_BLACK)`.

Examples: [OLED_HelloWorld](examples/OLED_HelloWorld), [OLED_LongText](examples/OLED_LongText) (word wrap), [OLED_LiveValues](examples/OLED_LiveValues).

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

**OLED და TFT ეკრანებისთვის** (SSD1306, ST7735 და სხვა) არის `GeorgianGFX`. მათზე 8-ასოიანი შეზღუდვა არ მოქმედებს: შეგიძლია რამდენიც გინდა იმდენი ქართული ტექსტი დაწერო, გრძელი წინადადება კი თავისით გადადის ახალ ხაზზე. იხილე `examples/OLED_*` მაგალითები.

* ტექსტი პირდაპირ ქართულად იწერება: `ka.print(0, 0, "გამარჯობა!");`, მერე `ka.update();`
* **მთავარი წესი:** ეკრანს მხოლოდ 8 საკუთარი სიმბოლო აქვს, ამიტომ ერთ ეკრანზე მაქსიმუმ **8 სხვადასხვა ქართული ასო** ეტევა. ერთი და იგივე ასოს გამეორება არაფერს ხარჯავს. ზედმეტი ასო ლათინური კლავიშით გამოჩნდება (ყ → y, შ → S), ასე რომ ტექსტი არ ფუჭდება.
* მოკლე სიტყვები აირჩიე, ხოლო რიცხვები და ერთეულები ლათინურად დაწერე (`23°C`).
* ასო თუ არ მოგწონს, გახსენი [ონლაინ რედაქტორი](https://nickfmbg.github.io/GeorgianLCD/) და პიქსელებზე დაჭერით გადახატე.

## License

MIT. See [LICENSE](LICENSE).
