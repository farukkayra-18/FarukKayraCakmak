// STM32 Nucleo-C031C6 I2C Example
// Simulation: https://wokwi.com/projects/365421666018061313

#include "LiquidCrystal_I2C.h"
#include <Servo.h>

#define I2C_ADDR    0x27
#define LCD_COLUMNS 20
#define LCD_LINES   4

LiquidCrystal_I2C lcd(I2C_ADDR, LCD_COLUMNS, LCD_LINES);
Servo motor;

int sensorPin = A0;

void setup() {
  Serial.setRx(D0);
  Serial.setTx(D1);
  Serial.begin(9600, SERIAL_8N1);
  Serial.println("Program Basladi!");

  lcd.init();
  lcd.backlight();

  motor.attach(9);
}

void loop() {
  int potDeger = analogRead(sensorPin);
  int aci = map(potDeger, 0, 1023, 0, 180);

  motor.write(aci);

  lcd.setCursor(0,0);
  lcd.print("Aci:");
  lcd.print(aci);
  lcd.print("     ");

  delay(20);
}
