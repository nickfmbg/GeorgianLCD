// GeorgianGFX - live values. With two colours (text + background) every
// character also paints its background, so you can overwrite a value in
// place without clearing the whole screen.

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <GeorgianGFX.h>

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
GeorgianGFX<Adafruit_SSD1306> ka(oled);

void setup() {
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  oled.clearDisplay();
  ka.setTextColor(SSD1306_WHITE, SSD1306_BLACK);

  ka.setTextSize(1);
  ka.printAt(0, 0, "სენსორი");          // "sensor"
  oled.drawFastHLine(0, 11, 128, SSD1306_WHITE);
  ka.printAt(0, 18, "ტემპ.");           // "temp."
  ka.printAt(0, 30, "ტენი");            // "humidity"
  ka.printAt(0, 42, "დრო");             // "time"
}

void loop() {
  int temp = 20 + (millis() / 1000) % 10;   // replace with your sensor
  int hum  = 40 + (millis() / 700) % 30;
  unsigned long s = millis() / 1000;

  ka.setCursor(48, 18); ka.printf("%2d°C  ", temp);
  ka.setCursor(48, 30); ka.printf("%2d%%  ", hum);
  ka.setCursor(48, 42); ka.printf("%02lu:%02lu  ", s / 60, s % 60);
  oled.display();
  delay(200);
}
