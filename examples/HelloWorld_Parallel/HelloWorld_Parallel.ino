// GeorgianLCD - Hello World on a 16x2 LCD wired directly (4-bit parallel)
// Uses the built-in LiquidCrystal library.
//
// Wiring (like the classic Arduino example):
//   LCD RS -> 12, E -> 11, D4 -> 5, D5 -> 4, D6 -> 3, D7 -> 2
//   RW -> GND, VSS -> GND, VDD -> 5V, V0 -> middle of a 10k pot (contrast)

#include <LiquidCrystal.h>
#include <GeorgianLCD.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
GeorgianLCD<LiquidCrystal> ka(lcd, 16, 2);

void setup() {
  lcd.begin(16, 2);
  ka.begin();

  ka.center(0, "გამარჯობა!");
  ka.center(1, "Arduino LCD");
  ka.update();
}

void loop() {}
