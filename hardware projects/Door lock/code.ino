#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <Servo.h>

// LCD setup (I2C address 0x27 or 0x3F, try both if needed)
LiquidCrystal_I2C lcd(0x27, 16, 2);

Servo myServo;

// Keypad setup
const byte ROWS = 4;
const byte COLS = 4;
char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[ROWS] = {9, 8, 7, 6}; 
byte colPins[COLS] = {5, 4, 3, 2}; 

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String password = "1470";  
String input = "";

int buzzer = 10;  

void setup() {
  lcd.init();        
  lcd.backlight();   
  lcd.setCursor(0,0);
  lcd.print("Door Lock System");
  delay(2000);
  lcd.clear();
  
  myServo.attach(11); 
  myServo.write(0); // Locked position
  pinMode(buzzer, OUTPUT);
}

void loop() {
  lcd.setCursor(0,0);
  lcd.print("Enter Password:");
  lcd.setCursor(0,1);
  lcd.print(input);  

  char key = keypad.getKey();
  
  if (key) {
    if (key == '#') {  // Enter key
      if (input == password) {
        lcd.clear();
        lcd.print("Access Granted");
        myServo.write(90); // Unlock
        delay(5000);       
        myServo.write(0);  // Lock again
        lcd.clear();
      } else {
        lcd.clear();
        lcd.print("Wrong Password");
        digitalWrite(buzzer, HIGH);
        delay(1000);
        digitalWrite(buzzer, LOW);
        lcd.clear();
      }
      input = ""; // Reset input
    } else if (key == '*') {
      input = ""; // Clear input if * pressed
      lcd.clear();
    } else {
      input += key; 
    }
  }
}