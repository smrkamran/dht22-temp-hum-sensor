#include "DHT.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define DHTPIN 4

#define OLED_SDA 6
#define OLED_SCL 7


// Uncomment whatever type you're using!
//#define DHTTYPE DHT11   // DHT 11
#define DHTTYPE DHT22  // DHT 22  (AM2302), AM2321

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// 16x16 thermometer
static const unsigned char PROGMEM temp_icon16[] = {
  0x00, 0x70, 0x00, 0x00, 0xd8, 0x00, 0x01, 0x8c, 0x00, 0x01, 0x04, 0xe0, 0x01, 0x04, 0x00, 0x01,
  0x04, 0x00, 0x01, 0x24, 0xe0, 0x01, 0x24, 0x00, 0x01, 0x24, 0xe0, 0x01, 0x24, 0xe0, 0x01, 0x24,
  0x00, 0x01, 0x24, 0xe0, 0x01, 0x24, 0xe0, 0x01, 0x24, 0x00, 0x03, 0x26, 0x00, 0x02, 0x23, 0x00,
  0x06, 0xfb, 0x00, 0x04, 0x89, 0x00, 0x04, 0x89, 0x00, 0x06, 0xd9, 0x00, 0x06, 0x73, 0x00, 0x03,
  0x06, 0x00, 0x01, 0xdc, 0x00, 0x00, 0xf8, 0x00
};
// 16x16 water drop
static const unsigned char PROGMEM hum_icon16[] = {
  0x00, 0x00, 0x00, 0x00, 0x18, 0x00, 0x00, 0x3c, 0x00, 0x00, 0x24, 0x00, 0x00, 0x66, 0x00, 0x00,
  0xc3, 0x00, 0x01, 0x81, 0x80, 0x01, 0x81, 0x80, 0x03, 0x00, 0xc0, 0x02, 0x00, 0x40, 0x06, 0x00,
  0x60, 0x04, 0x00, 0x20, 0x0c, 0x00, 0x30, 0x0c, 0x00, 0x30, 0x08, 0x01, 0x10, 0x08, 0x01, 0x10,
  0x08, 0x01, 0x10, 0x0c, 0x03, 0x30, 0x04, 0x1e, 0x20, 0x06, 0x00, 0x60, 0x03, 0x00, 0xc0, 0x01,
  0xc3, 0x80, 0x00, 0x7e, 0x00, 0x00, 0x00, 0x00
};

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Wire.begin(6, 7);
  Serial.begin(115000);
  dht.begin();

  // Most I2C SSD1306 use 0x3C (sometimes 0x3D)
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for (;;)
      ;  // hang if not found
  }
  display.clearDisplay();
  display.drawBitmap(0, 0, temp_icon16, 24, 24, SSD1306_WHITE);
  display.drawBitmap(0, 32, hum_icon16, 24, 24, SSD1306_WHITE);

  display.setFont();
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);
  display.setTextWrap(false);

  setTempHum(dht.readTemperature(), dht.readHumidity());
  display.display();
}

void loop() {
  delay(2000);  // DHT needs ~2s between reads
  float h = dht.readHumidity();
  float t = dht.readTemperature();  // Celsius

  if (isnan(h) || isnan(t)) {
    Serial.println(F("Failed to read from DHT sensor!"));
    return;
  }
  setTempHum(t, h);
}

void setTempHum(float temp, float hum) {
  // Clear only the text areas (keep icons intact)
  display.fillRect(30, 0, 98, 28, SSD1306_BLACK);   // area right of top icon
  display.fillRect(30, 32, 98, 28, SSD1306_BLACK);  // area right of bottom icon

  display.setFont();  // built-in 5x7
  display.setTextSize(2);
  display.setTextColor(SSD1306_WHITE);  // or setTextColor(WHITE, BLACK)
  display.setTextWrap(false);
  display.cp437(true);  // enable extended chars

  display.setCursor(32, 6);
  display.print(temp, 1);  // 1 decimal place
  display.write(248);      // ° (degree symbol)
  display.print("C");

  display.setCursor(32, 38);
  display.print(hum, 0);  // integer %
  display.print("%");

  display.display();  // PUSH updates now
}