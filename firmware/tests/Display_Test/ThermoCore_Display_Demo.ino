#include <Wire.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

DHT dht(23, DHT11);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  Serial.begin(115200);
  dht.begin();
  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED initialization failed!");
    while (true) delay(1000);
  }
}

void loop() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(25, 3);
  display.println("MQ THERMOCORE");
  display.drawLine(0, 14, 127, 14, SSD1306_WHITE);

  if (isnan(temp) || isnan(hum)) {
    display.setCursor(0, 28);
    display.println("Sensor error!");
  } else {
    display.setTextSize(1);
    display.setCursor(0, 24);
    display.print("TEMP");

    display.setTextSize(2);
    display.setCursor(48, 20);
    display.print(temp, 1);
    display.print("C");

    display.setTextSize(1);
    display.setCursor(0, 48);
    display.print("HUMID");

    display.setTextSize(2);
    display.setCursor(48, 44);
    display.print(hum, 1);
    display.print("%");
  }

  display.display();
  delay(2000);
}
