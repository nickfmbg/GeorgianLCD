// GeorgianLCD - shows all 33 letters, 8 at a time, with the Latin key
// underneath. Use it to check (and then improve) the font on your LCD:
// open extras/glyph-editor.html to redraw a letter.

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <GeorgianLCD.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
GeorgianLCD<LiquidCrystal_I2C> ka(lcd, 16, 2);

void setup() {
  lcd.init();
  lcd.backlight();
  ka.begin();
}

void loop() {
  for (uint8_t first = 0; first < GEO_COUNT; first += 8) {
    ka.clear();
    for (uint8_t i = 0; i < 8 && first + i < GEO_COUNT; i++) {
      ka.put(i * 2, 0, georgian::LETTER + first + i);
      ka.put(i * 2, 1, georgian::latin(first + i));
    }
    ka.update();
    delay(2500);
  }
}
