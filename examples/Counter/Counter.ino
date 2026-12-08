// GeorgianLCD - a live counter. update() only rewrites the cells that
// changed, so it is fast enough to call many times per second.
//
// Remember the one rule: an HD44780 holds only 8 custom characters, so at
// most 8 DIFFERENT Georgian letters can be on the screen at once. Here:
// მ თ ვ ლ ე ი + წ ა = 8. Extra letters would show as Latin keys (წ -> w).

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <GeorgianLCD.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
GeorgianLCD<LiquidCrystal_I2C> ka(lcd, 16, 2);

void setup() {
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  ka.begin();
  ka.print(0, 0, "მთვლელი");                 // "counter"
}

void loop() {
  ka.clearRow(1);
  ka.printf(0, 1, "%lu წამი", millis() / 1000);   // "N seconds"
  if (!ka.update()) {
    Serial.print(ka.missing());
    Serial.println(" letters did not fit");
  }
  delay(200);
}
