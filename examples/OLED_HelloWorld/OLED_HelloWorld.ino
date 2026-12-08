// GeorgianGFX - Hello World on a 128x64 SSD1306 OLED (I2C)
//
// Wiring:  OLED SDA -> SDA, SCL -> SCL, VCC -> 3.3V or 5V, GND -> GND
//          (Uno: A4/A5 · ESP32: 21/22 · ESP8266 NodeMCU: D2/D1)
// Needs "Adafruit SSD1306" (and Adafruit GFX) from the Library Manager.
// Blank screen? Try address 0x3D instead of 0x3C.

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
  ka.center(4, "გამარჯობა!");          // "Hello!", 10 letters x 12 px = 120 px

  ka.setTextSize(1);
  ka.center(30, "ქართული ასოები");      // "Georgian letters"
  ka.center(44, "OLED ეკრანზე");        // "on an OLED screen"

  oled.display();                       // nothing shows until display()
}

void loop() {}
