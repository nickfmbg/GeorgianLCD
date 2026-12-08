// GeorgianLCD - Hello World on a 16x2 LCD with an I2C backpack (PCF8574)
//
// Wiring:  LCD SDA -> SDA, SCL -> SCL, VCC -> 5V, GND -> GND
//          (Uno: A4/A5 · ESP32: 21/22 · ESP8266 NodeMCU: D2/D1)
// Needs the "LiquidCrystal I2C" library (Frank de Brabander) from the Library Manager.
// If the screen stays blank, try address 0x3F and turn the contrast pot on the back.

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <GeorgianLCD.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
GeorgianLCD<LiquidCrystal_I2C> ka(lcd, 16, 2);

void setup() {
  lcd.init();
  lcd.backlight();
  ka.begin();

  ka.center(0, "გამარჯობა!");   // "Hello!"
  ka.center(1, "Arduino LCD");
  ka.update();                  // nothing shows until update()
}

void loop() {}
