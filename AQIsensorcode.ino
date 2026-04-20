#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Adafruit_PM25AQI.h"
#include <SoftwareSerial.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

SoftwareSerial pmSerial(2, 3); 
Adafruit_PM25AQI aqi = Adafruit_PM25AQI();

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10);
  
  // Using F() saves huge amounts of precious RAM!
  Serial.println(F("Starting Dual Output Test..."));

  pmSerial.begin(9600);

  // Initialize OLED (Check if your test sketch used 0x3C or 0x3D!)
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("ERROR: OLED failed to initialize (Out of RAM or wrong address)"));
    for(;;); 
  }
  
  // Initialize AQI Sensor
  if (! aqi.begin_UART(&pmSerial)) { 
    Serial.println(F("ERROR: Could not find PM 2.5 sensor!"));
    while (1) delay(10);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 10);
  display.println(F("AQI Booting..."));
  display.display();
  
  Serial.println(F("Setup complete. Waiting for first data packet..."));
  delay(3000);
}

void loop() {
  PM25_AQI_Data data;
  
  if (! aqi.read(&data)) {
    Serial.println(F("Could not read... Check TXD wire or press pins down!"));
    delay(500);  
    return; 
  }

  // Laptop Output
  Serial.println(F("--- NEW READING ---"));
  Serial.print(F("PM 1.0: ")); Serial.print(data.pm10_standard);
  Serial.print(F("  |  PM 2.5: ")); Serial.print(data.pm25_standard);
  Serial.print(F("  |  PM 10: ")); Serial.println(data.pm100_standard);

  // Screen Output
  display.clearDisplay(); 
  
  display.setTextSize(2); 
  display.setCursor(0, 0);
  display.print(F("PM2.5:"));
  display.print(data.pm25_standard);
  
  display.setTextSize(1); 
  display.setCursor(0, 30);
  display.print(F("PM 10: "));
  display.print(data.pm100_standard);

  display.setCursor(0, 45);
  display.print(F("Part >0.3: "));
  display.print(data.particles_03um);

  display.display();

  delay(1000); 
}