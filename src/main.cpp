#include <Arduino.h>
#include <Wire.h>             // I2C
#include <Adafruit_GFX.h>     // กราฟฟิก
#include <Adafruit_SSD1306.h> //จอ

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

const int potPin = A0;
const int ledPin = 9;
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1); // ไม่ใช้ขา reset แยก

void setup()
{
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);
  Wire.begin(); // เริ่ม I2C

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
  {
    Serial.println(F("SSD1306 not found at 0x3C (try 0x3D)"));
    for (;;)
      ;
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("OLED ready!"));
  display.display();
  delay(800);
}

void loop()
{

  int raw = analogRead(potPin);

  int pwm = map(raw, 0, 1023, 0, 255);

  analogWrite(ledPin, pwm);

  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("Pot->LED via OLED"));

  display.setCursor(0, 12);
  display.print(F("ADC: "));
  display.println(raw);

  display.setCursor(0, 24);
  display.print(F("PWM: "));
  display.println(pwm);

  int barWidth = map(raw, 0, 1023, 0, SCREEN_WIDTH);
  int barHeight = 16;
  int barY = 40;

  display.drawRect(0, barY, SCREEN_WIDTH, barHeight, SSD1306_WHITE);

  if (barWidth > 0)
  {
    display.fillRect(0, barY, barWidth, barHeight, SSD1306_WHITE);
  }

  display.display();

  delay(50);
}
