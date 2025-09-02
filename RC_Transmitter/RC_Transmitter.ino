#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>

const uint64_t pipeOut = 0xF9E8F0F0E1LL;
RF24 radio(9, 10); // CE, CSN

struct Signal {
  byte aileronL;
  byte aileronR;
  byte elevator;
  byte rudder;
  byte throttle1;
  byte throttle2;
  byte wheel1;
  byte wheel2;
};

Signal data;

void ResetData() {
  data.aileronL = 127;
  data.aileronR = 127;
  data.elevator = 127;
  data.rudder = 127;
  data.throttle1 = 0;
  data.throttle2 = 0;
  data.wheel1 = 0;
  data.wheel2 = 0;
}

void setup() {
  Serial.begin(250000);
  radio.begin();
  radio.stopListening();
  radio.openWritingPipe(pipeOut);
  radio.setAutoAck(false);
  radio.setCRCLength(RF24_CRC_8);
  radio.setDataRate(RF24_1MBPS);
  radio.setPALevel(RF24_PA_MAX);
  radio.setChannel(108);
  pinMode(2, INPUT_PULLUP); // wheel1
  pinMode(3, INPUT_PULLUP); // wheel2
  ResetData();
  delay(1000);
}

int mapThrottle(int val, int lower, int upper, bool reverse) {
  val = constrain(val, lower, upper);
  val = map(val, lower, upper, 0, 200);
  return reverse ? 200 - val : val;
}

int mapControl(int val, int lower, int middle, int upper, bool reverse) {
  val = constrain(val, lower, upper);
  if (val < middle)
    val = map(val, lower, middle, 0, 128);
  else
    val = map(val, middle, upper, 128, 255);
  return reverse ? 255 - val : val;
}

void loop() {
  int aileronRaw = analogRead(A0);
  data.aileronL = mapControl(aileronRaw, 12, 524, 1020, true);   // Left
  data.aileronR = mapControl(aileronRaw, 12, 524, 1020, false);  // Right (inverted)
  data.elevator = mapControl(analogRead(A1), 12, 524, 1020, false);
  data.rudder   = mapControl(analogRead(A4), 12, 524, 1020, false);
  data.throttle1 = mapThrottle(analogRead(A2), 0, 1023, true);
  data.throttle2 = mapThrottle(analogRead(A3), 0, 1023, true);
  data.wheel1 = !digitalRead(2) * 255;  // 0 or 255
  data.wheel2 = !digitalRead(3) * 255;  // 0 or 255

  radio.write(&data, sizeof(Signal));

  Serial.print("AileronL: "); Serial.print(data.aileronL);
  Serial.print("  AileronR: "); Serial.print(data.aileronR);
  Serial.print("  Elevator: "); Serial.print(data.elevator);
  Serial.print("  Rudder: "); Serial.print(data.rudder);
  Serial.print("  Throttle1: "); Serial.print(data.throttle1);
  Serial.print("  Throttle2: "); Serial.print(data.throttle2);
  Serial.print("  Wheel1: "); Serial.print(data.wheel1);
  Serial.print("  Wheel2: "); Serial.println(data.wheel2);

  delay(20);
}
