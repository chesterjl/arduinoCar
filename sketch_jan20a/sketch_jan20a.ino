#include <Servo.h>
#include <IRremote.hpp>

Servo radarServo;
const int IR_RECEIVE_PIN = 7;

// MOTOR PINS 
int motor1Pin1 = 2; 
int motor1Pin2 = 3;
int motor2Pin1 = 4; 
int motor2Pin2 = 5;

// ULTRASONIC PINS
int trigPin = 10; 
int echoPin = 11;

String carStateMode = "Manual"; 

void setup() {
  Serial.begin(9600);

  IrReceiver.begin(IR_RECEIVE_PIN, ENABLE_LED_FEEDBACK);

  pinMode(motor1Pin1, OUTPUT); 
  pinMode(motor1Pin2, OUTPUT);
  pinMode(motor2Pin1, OUTPUT); 
  pinMode(motor2Pin2, OUTPUT);

  radarServo.attach(8);
  radarServo.write(90);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  stopRobot();
  delay(1000);
}

void loop() {
  if (IrReceiver.decode()) {
    unsigned long receivedValue = IrReceiver.decodedIRData.decodedRawData;
    Serial.println(receivedValue, HEX);

    if (receivedValue == 0xBF40FF00 || receivedValue == 0xBB44FF00) {
      if (carStateMode == "Auto") {
        carStateMode = "Manual";
        stopRobot();
      } else {
        carStateMode = "Auto";
      }
      Serial.print("Mode: ");
      Serial.println(carStateMode);
    }

    // MANUAL CONTROL
    else if (carStateMode == "Manual") {
      switch (receivedValue) {
        case 0xE718FF00: forward();   break;
        case 0xAD52FF00: backward();  break;
        case 0xF708FF00: left();      break;
        case 0xA55AFF00: right();     break;
        case 0xE31CFF00: stopRobot(); break;
      }
    }

    IrReceiver.resume();
  }

  // AUTO MODE
  if (carStateMode == "Auto") {
    int distance = getDistance();
    if (distance > 0 && distance < 15) {
      stopRobot();
      delay(50);

      backward();
      delay(200);

      stopRobot();
      delay(50);

      choosePath();
    } else {
      forward();
      delay(10);
    }
  }
}


int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000); // TIMEOUT
  if (duration == 0) return -1;

  return duration * 0.034 / 2;
}

void choosePath() {
  radarServo.write(0);
  delay(400);
  int rightDist = getDistance();

  radarServo.write(180);
  delay(400);
  int leftDist = getDistance();

  radarServo.write(90);
  delay(200);

  if (leftDist > rightDist && leftDist > 15) {
    left();
    delay(300);
  } else if (rightDist >= leftDist && rightDist > 15) {
    right();
    delay(300);
  } else {
    backward();
    delay(200);
    right();
    delay(300);
  }

  stopRobot();
}

void forward() {
  digitalWrite(motor1Pin1, HIGH);
  digitalWrite(motor1Pin2, LOW);
  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, HIGH);
}

void backward() {
  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, HIGH);

  digitalWrite(motor2Pin1, HIGH);
  digitalWrite(motor2Pin2, LOW);
}

void left() {
  digitalWrite(motor1Pin1, HIGH);
  digitalWrite(motor1Pin2, LOW);

  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, LOW);
}

void right() {
  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, LOW);

  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, HIGH);

}

void stopRobot() {
  digitalWrite(motor1Pin1, LOW);
  digitalWrite(motor1Pin2, LOW);

  digitalWrite(motor2Pin1, LOW);
  digitalWrite(motor2Pin2, LOW);
}
