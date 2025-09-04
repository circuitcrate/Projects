#include <LiquidCrystal.h>

// Pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

void setup() {
  lcd.begin(16, 2); 
  lcd.print("Welcome to");
  lcd.setCursor(0, 1);
  lcd.print("Digital Notice!");
}

void loop() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Class starts at");
  lcd.setCursor(0, 1);
  lcd.print("10:00 AM");
  delay(3000);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Exam on 20th");
  lcd.setCursor(0, 1);
  lcd.print("Best of Luck!");
  delay(3000);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Holiday Notice:");
  lcd.setCursor(0, 1);
  lcd.print("15th Aug");
  delay(3000);
}
 