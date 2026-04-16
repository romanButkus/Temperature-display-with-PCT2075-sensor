#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <PCT2075.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
PCT2075 sensor(0x37, &Wire);

void setup() {
  Serial.begin(115200);

  Wire.begin(6,7);
  delay(200);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED fail");
    while(1);
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.setCursor(20,25);
  display.println("Starting...");
  display.display();

  delay(1000);

  if(!sensor.begin()) {
    Serial.println("Sensor fail");
    display.clearDisplay();
    display.setCursor(0,20);
    display.println("Sensor Fail");
    display.display();
    while(1);
  }

  Serial.println("Ready");
}

void loop() {
  float t = sensor.getTemperature();

  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(28,0);
  display.println("ROOM TEMP");

  display.setTextSize(3);
  display.setCursor(12,28);
  display.print(t,1);
  display.print("C");

  display.display();

  delay(1000);
}