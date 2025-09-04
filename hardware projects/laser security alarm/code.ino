int buttonPin = 2;  
int buzzer = 8;     

void setup() {
  pinMode(buttonPin, INPUT_PULLUP); // button pressed = LOW
  pinMode(buzzer, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int buttonState = digitalRead(buttonPin);

  if (buttonState == LOW) {   // button pressed = beam broken
    digitalWrite(buzzer, HIGH);  // Alarm ON
    Serial.println("ALARM! Beam Broken");
  } else {
    digitalWrite(buzzer, LOW);   // Alarm OFF
    Serial.println("Safe");
  }
  delay(100);
}
