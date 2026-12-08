// GeorgianGFX - long text with automatic word wrap.
// OLEDs have no limit on how many different Georgian letters you show.

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <GeorgianGFX.h>

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
GeorgianGFX<Adafruit_SSD1306> ka(oled);

const char *const PAGES[] = {
  "საქართველო მდებარეობს კავკასიაში, შავი ზღვის აღმოსავლეთ სანაპიროზე.",
  "ქართული ანბანი 33 ასოსგან შედგება.",
  "ABC + აბგ: ლათინური და ქართული ერთად!",
};

void setup() {
  oled.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  ka.setTextColor(SSD1306_WHITE);
  ka.setTextSize(1);
}

void loop() {
  for (const char *text : PAGES) {
    oled.clearDisplay();
    ka.setCursor(0, 0);
    ka.print(text);                     // wraps whole words at the screen edge
    oled.display();
    delay(4000);
  }
}
