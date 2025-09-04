#include <Servo.h>

Servo myservo;

const int trigPin = 9;
const int echoPin = 10;
const int servoPin = 3;
const int ledPin   = 7;   // LED control

long duration;
int distance;

void setup() {
  myservo.attach(servoPin);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  myservo.write(0); // Lid closed initially
  digitalWrite(ledPin, LOW);
  Serial.begin(9600);
}

int readDistanceCm() {
  // Send ultrasonic pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Measure echo
  duration = pulseIn(echoPin, HIGH, 30000); // 30 ms timeout
  if (duration == 0) return 999; // no reading (out of range)
  int dist = duration * 0.034 / 2;
  return dist;
}

void loop() {
  distance = readDistanceCm();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance <= 15) {
    myservo.write(90);      // Open lid
    digitalWrite(ledPin, HIGH); // Turn LED ON
    delay(3000);            // Keep open for 3 seconds
  } else {
    myservo.write(0);       // Close lid
    digitalWrite(ledPin, LOW);  // Turn LED OFF
  }

  delay(200);
}