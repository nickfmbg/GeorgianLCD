// GeorgianLCD - your own icons next to Georgian text.
// Glyphs share the 8 custom slots with Georgian letters:
// მ ი ყ ვ ა რ ს (7 letters) + the heart = 8.

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <GeorgianLCD.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
GeorgianLCD<LiquidCrystal_I2C> ka(lcd, 16, 2);

const uint8_t HEART[8] = {0x00, 0x0A, 0x1F, 0x1F, 0x0E, 0x04, 0x00, 0x00};
const uint8_t HEART_ID = 0;

void setup() {
  lcd.init();
  lcd.backlight();
  ka.begin();
  ka.addGlyph(HEART_ID, HEART, '<');   // '<' is shown if it ever doesn't fit

  ka.print(0, 0, "მიყვარს");           // "I love"
  ka.put(8, 0, georgian::GLYPH + HEART_ID);
  ka.print(0, 1, "Arduino");
  ka.update();
}

void loop() {}
