#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <Servo.h>

// Define servos for airplane control
Servo leftAileron, rightAileron;  // Ailerons (roll)
Servo leftMotor, rightMotor;      // Motors (throttle)
Servo elevator, rudder;           // Elevator and rudder
Servo noseWheel, gearServo;       // Aux channels

// PWM signal variables
int pwm_leftAileron, pwm_rightAileron;
int pwm_leftMotor, pwm_rightMotor;
int pwm_elevator, pwm_rudder;
int pwm_noseWheel, pwm_gearServo;

// NRF24L01 data structure
struct Signal {
  byte throttle1;
  byte throttle2;
  byte yaw;
  byte pitch;
  byte roll;
  byte aux1;
  byte aux2;
  byte aux3;
};

Signal data;

// Radio pipe
const uint64_t pipeIn = 0xF9E8F0F0E1LL;
RF24 radio(9, 10); // CE, CSN

void ResetData() {
  data.roll = 127;
  data.pitch = 127;
  data.throttle1 = 0;
  data.throttle2 = 0;
  data.yaw = 127;
  data.aux1 = 127;
  data.aux2 = 0;
  data.aux3 = 0;
}

void setup() {
  Serial.begin(115200);

  // Initialize RF24
  radio.begin();
  radio.openReadingPipe(1, pipeIn);
  radio.setAutoAck(false);
  radio.setCRCLength(RF24_CRC_8);
  radio.setDataRate(RF24_1MBPS);
  radio.setPALevel(RF24_PA_MAX);
  radio.setChannel(108);
  radio.startListening();

  // Attach servos to corresponding pins
  leftAileron.attach(8);   // CH1
  rightAileron.attach(7);  // CH2
  leftMotor.attach(6);     // CH3
  rightMotor.attach(5);    // CH4
  elevator.attach(4);      // CH5
  rudder.attach(3);        // CH6
  noseWheel.attach(2);     // CH7
  gearServo.attach(0);     // CH8

  ResetData();
  delay(1000);
}

unsigned long lastRecvTime = 0;

void recvData() {
  while (radio.available()) {
    radio.read(&data, sizeof(Signal));
    lastRecvTime = millis();
  }
}

void loop() {
  recvData();
  unsigned long now = millis();

  // If no data received for 1 second, reset channels
  if (now - lastRecvTime > 1000) {
    ResetData();
  }

  // Map controls to PWM values (1000–2000 µs for servos)
  pwm_leftAileron  = map(data.roll, 0, 255, 1000, 2000);
  pwm_rightAileron = map(data.roll, 0, 255, 2000, 1000); // Inverted for opposite wing

  pwm_leftMotor  = map(data.throttle1, 0, 200, 1000, 2100);
  pwm_rightMotor = map(data.throttle2, 0, 200, 1000, 2100);

  pwm_elevator = map(data.pitch, 0, 255, 1000, 2000);
  pwm_rudder   = map(data.yaw, 0, 255, 1000, 2000);

  pwm_noseWheel = data.aux2 == 1 ? 2000 : 1000;
  pwm_gearServo = data.aux3 == 1 ? 2000 : 1000;

  // Write to servos
  leftAileron.writeMicroseconds(pwm_leftAileron);
  rightAileron.writeMicroseconds(pwm_rightAileron);
  leftMotor.writeMicroseconds(pwm_leftMotor);
  rightMotor.writeMicroseconds(pwm_rightMotor);
  elevator.writeMicroseconds(pwm_elevator);
  rudder.writeMicroseconds(pwm_rudder);
  noseWheel.writeMicroseconds(pwm_noseWheel);
  gearServo.writeMicroseconds(pwm_gearServo);

  // Debugging output
  Serial.print("Roll: "); Serial.print(data.roll);
  Serial.print("  Pitch: "); Serial.print(data.pitch);
  Serial.print("  Yaw: "); Serial.print(data.yaw);
  Serial.print("  Throttle1: "); Serial.print(data.throttle1);
  Serial.print("  Throttle2: "); Serial.print(data.throttle2);
  Serial.print("  Aux2 (Nose): "); Serial.print(data.aux2);
  Serial.print("  Aux3 (Gear): "); Serial.println(data.aux3);
}
