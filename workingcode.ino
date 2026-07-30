#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// OLED settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// DHT sensor settings
#define DHTPIN 11       // DHT22 data pin
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// Fan pin
const int FAN_PIN = 9;  // PWM pin

void setup() {
  Serial.begin(9600);

  dht.begin();

  // OLED setup
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED not found"));
    while (1);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);

  pinMode(FAN_PIN, OUTPUT);
  analogWrite(FAN_PIN, 0); // Fan OFF at start
}

void loop() {
  delay(2500);  // Delay for stable DHT readings

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  display.clearDisplay();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Error: No Sensor Detected");

    display.setCursor(0, 0);
    display.println("Error: No Sensor");
    analogWrite(FAN_PIN, 0); // Turn off fan
  } else {
    Serial.print("Temp: ");
    Serial.print(temperature);
    Serial.print(" C | Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");

    // Adjusted mapping for faster fan speed response
    int fanSpeed = map(temperature, 22, 35, 0, 255);
    fanSpeed = constrain(fanSpeed, 0, 255);
    if (temperature < 22) fanSpeed = 0;

    analogWrite(FAN_PIN, fanSpeed);

    display.setCursor(0, 0);
    display.print("Temp: ");
    display.print(temperature);
    display.print(" C");

    display.setCursor(0, 10);
    display.print("Humidity: ");
    display.print(humidity);
    display.print(" %");

    display.setCursor(0, 20);
    display.print("Fan Speed: ");
    display.print(map(fanSpeed, 0, 255, 0, 100));
    display.print("%");

    if (fanSpeed == 0) {
      display.setCursor(0, 30);
      display.print("Fan Status: OFF");
    } else {
      display.setCursor(0, 30);
      display.print("Fan Status: ON ");
    }
  }

  display.display();
}
