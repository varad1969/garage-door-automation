#include <Servo.h>

Servo doorServo;

const int btnOpenPin = 2;
const int btnClosePin = 3;
const int ledGreenPin = 12;
const int ledRedPin = 13;
const int servoPin = 9;

const int CLOSED_ANGLE = 0;
const int OPEN_ANGLE = 90;

int currentAngle = CLOSED_ANGLE;
bool isOpen = false;

void moveDoor(int targetAngle) {
  if (targetAngle > currentAngle) {
    for (int angle = currentAngle; angle <= targetAngle; angle++) {
      doorServo.write(angle);
      delay(15);
    }
  } else {
    for (int angle = currentAngle; angle >= targetAngle; angle--) {
      doorServo.write(angle);
      delay(15);
    }
  }
  currentAngle = targetAngle;
}

void setup() {
  pinMode(btnOpenPin, INPUT_PULLUP);
  pinMode(btnClosePin, INPUT_PULLUP);
  pinMode(ledGreenPin, OUTPUT);
  pinMode(ledRedPin, OUTPUT);

  doorServo.attach(servoPin);
  doorServo.write(CLOSED_ANGLE);

  // Door starts closed - red LED on
  digitalWrite(ledGreenPin, LOW);
  digitalWrite(ledRedPin, HIGH);

  Serial.begin(9600);
  Serial.println("Garage Door Controller Ready");
  Serial.println("Door is CLOSED");
}

void loop() {
  // OPEN button pressed (LOW because of INPUT_PULLUP)
  if (digitalRead(btnOpenPin) == LOW && !isOpen) {
    delay(50); // debounce
    if (digitalRead(btnOpenPin) == LOW) {
      Serial.println("Opening door...");
      moveDoor(OPEN_ANGLE);
      isOpen = true;
      digitalWrite(ledGreenPin, HIGH);
      digitalWrite(ledRedPin, LOW);
      Serial.println("Door is OPEN");
      while (digitalRead(btnOpenPin) == LOW); // wait for release
    }
  }

  // CLOSE button pressed
  if (digitalRead(btnClosePin) == LOW && isOpen) {
    delay(50); // debounce
    if (digitalRead(btnClosePin) == LOW) {
      Serial.println("Closing door...");
      moveDoor(CLOSED_ANGLE);
      isOpen = false;
      digitalWrite(ledGreenPin, LOW);
      digitalWrite(ledRedPin, HIGH);
      Serial.println("Door is CLOSED");
      while (digitalRead(btnClosePin) == LOW); // wait for release
    }
  }
}
