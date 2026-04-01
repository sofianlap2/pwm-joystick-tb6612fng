#include <SPI.h>
#include <RF24.h>

RF24 radio(9, 10);
const byte address[6] = "NODE1";

struct Data {
  int speed;
  int turn;
};

Data data;

// Motor A (Left)
const int AIN1 = 4;
const int AIN2 = 5;
const int PWMA = 3; // PWM

// Motor B (Right)
const int BIN1 = 7;
const int BIN2 = 8;
const int PWMB = 6; // PWM

void setup() {
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);

  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(PWMB, OUTPUT);

  radio.begin();
  radio.setChannel(108);
  radio.setDataRate(RF24_250KBPS);
  radio.openReadingPipe(0, address);
  radio.startListening();
}

void loop() {
  if (radio.available()) {
    radio.read(&data, sizeof(data));

    int leftMotor  = data.speed + data.turn;
    int rightMotor = data.speed - data.turn;

    leftMotor  = constrain(leftMotor, -255, 255);
    rightMotor = constrain(rightMotor, -255, 255);

    controlMotor(AIN1, AIN2, PWMA, leftMotor);
    controlMotor(BIN1, BIN2, PWMB, rightMotor);
  }
}

// Motor control function
void controlMotor(int in1, int in2, int pwmPin, int value) {
  int speed = abs(value);

  if (value > 0) {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
  } 
  else if (value < 0) {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
  } 
  else {
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
  }

  analogWrite(pwmPin, speed);
}