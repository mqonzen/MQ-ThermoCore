
#include <Wire.h>
#include <DHT.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// MQ ThermoCore V1

#define DHT_PIN 23
#define EN 18
#define IN1 17

DHT dht(DHT_PIN, DHT11);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

// Temperature thresholds
const float TEMP_ON = 27.0;
const float TEMP_OFF = 25.0;

// Keep false during software testing
const bool MOTOR_ENABLED = true;

bool fanOn = false;

void setup() {
  pinMode(EN, OUTPUT);
  pinMode(IN1, OUTPUT);

  digitalWrite(EN, LOW);
  digitalWrite(IN1, LOW);

  Serial.begin(115200);
  dht.begin();
  Wire.begin(21, 22);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED initialization failed!");
    while (true) delay(1000);
  }

  Serial.println("MQ ThermoCore V1 Started");
}

void loop() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  bool sensorError = isnan(temp) || isnan(hum);

  // Automatic cooling logic
  if (sensorError) {
    fanOn = false;
  } else if (temp >= TEMP_ON) {
    fanOn = true;
  } else if (temp <= TEMP_OFF) {
    fanOn = false;
  }

  // Motor control
  if (fanOn && MOTOR_ENABLED) {
    digitalWrite(IN1, HIGH);
    digitalWrite(EN, HIGH);
  } else {
    digitalWrite(EN, LOW);
    digitalWrite(IN1, LOW);
  }

  // OLED interface
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);

  display.setCursor(25, 3);
  display.println("MQ THERMOCORE");
  display.drawLine(0, 14, 127, 14, SSD1306_WHITE);

  if (sensorError) {
    display.setCursor(0, 26);
    display.println("SENSOR ERROR");

    display.setCursor(0, 48);
    display.println("FAN: OFF");

    Serial.println("Sensor error");
  } else {
    display.setCursor(0, 20);
    display.print("TEMP");

    display.setTextSize(2);
    display.setCursor(48, 17);
    display.print(temp, 1);
    display.print("C");

    display.setTextSize(1);
    display.setCursor(0, 39);
    display.print("HUMID");

    display.setCursor(48, 39);
    display.print(hum, 1);
    display.print("%");

    display.drawLine(0, 50, 127, 50, SSD1306_WHITE);

    display.setCursor(0, 55);

    if (!MOTOR_ENABLED) {
      display.print(fanOn ? "TEST: FAN ON" : "TEST: FAN OFF");
    } else {
      display.print(fanOn ? "FAN: COOLING" : "FAN: STANDBY");
    }

    // Serial monitoring
    Serial.print("Temperature: ");
    Serial.print(temp);
    Serial.print(" C | Humidity: ");
    Serial.print(hum);
    Serial.print("% | Fan request: ");
    Serial.println(fanOn ? "ON" : "OFF");
  }

  display.display();
  delay(2000);
}
