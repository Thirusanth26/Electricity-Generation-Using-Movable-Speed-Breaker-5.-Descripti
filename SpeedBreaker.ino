#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD configuration
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin configuration
const int irSensor = 2;
const int voltageSensor = A0;
const int redLED = 8;
const int greenLED = 9;

// Voltage sensor settings
const float referenceVoltage = 5.0;
const float sensorRatio = 5.0;

void setup() {
  pinMode(irSensor, INPUT);
  pinMode(redLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  lcd.init();
  lcd.backlight();

  Serial.begin(9600);

  lcd.setCursor(0, 0);
  lcd.print("Speed Breaker");
  lcd.setCursor(0, 1);
  lcd.print("Energy System");

  delay(2000);
  lcd.clear();
}

void loop() {

  int irValue = digitalRead(irSensor);

  int sensorValue = analogRead(voltageSensor);

  float voltage =
    (sensorValue * referenceVoltage / 1023.0)
    * sensorRatio;

  // Display voltage
  lcd.setCursor(0, 0);
  lcd.print("Voltage:       ");
  lcd.setCursor(9, 0);
  lcd.print(voltage, 2);
  lcd.print("V");

  // IR sensor detection
  if (irValue == LOW) {
    lcd.setCursor(0, 1);
    lcd.print("Object Detected ");
  } else {
    lcd.setCursor(0, 1);
    lcd.print("Monitoring...   ");
  }

  // LED indication
  if (voltage >= 5.0) {
    digitalWrite(greenLED, HIGH);
    digitalWrite(redLED, LOW);
  } else {
    digitalWrite(greenLED, LOW);
    digitalWrite(redLED, HIGH);
  }

  // Serial monitor
  Serial.print("Voltage: ");
  Serial.print(voltage);
  Serial.println(" V");

  delay(500);
}
