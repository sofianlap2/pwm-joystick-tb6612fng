#include <SPI.h>
#include <RF24.h>

RF24 radio(9, 10); // DO NOT CHANGE (internal RF-Nano wiring)
const byte address[6] = "NODE1";

struct Data {
  int speed;
  int turn;
};

Data data;

// Joystick pins
const int joyX = A0;
const int joyY = A1;

void setup() {
  radio.begin();
  radio.setChannel(108);
  radio.setDataRate(RF24_250KBPS);
  radio.openWritingPipe(address);
  radio.stopListening();
}

void loop() {
  int x = analogRead(joyX); // LEFT / RIGHT
  int y = analogRead(joyY); // FORWARD / BACKWARD

  // Dead zone (to avoid drift)
  if (x > 480 && x < 540) x = 512;
  if (y > 480 && y < 540) y = 512;

  // Map to -255 → 255
  data.speed = map(y, 0, 1023, -255, 255);
  data.turn  = map(x, 0, 1023, -255, 255);

  radio.write(&data, sizeof(data));

  delay(20); // faster response
}