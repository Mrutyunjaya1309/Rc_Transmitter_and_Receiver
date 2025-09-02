# 🛩️ RC Plane Transmitter and Receiver

Arduino-based RC transmitter and receiver system for controlling RC aircraft using nRF24L01 radio modules.

## 📡 Features

- 8-channel RC control system
- Uses nRF24L01 for reliable communication
- Dual throttle control for twin motors
- Aileron mixing for smooth roll control
- Landing gear and auxiliary channel support
- Fail-safe implementation for signal loss

## 🔧 Hardware Required

### Transmitter
- Arduino board (Uno/Nano)
- nRF24L01 radio module
- 4x analog joysticks/potentiometers
- 2x toggle switches
- Power supply (7.4V LiPo recommended)

### Receiver
- Arduino board (Nano recommended)
- nRF24L01 radio module
- 8x servo connections
- BEC or separate power for servos
- Power supply (5V from BEC)

## 📌 Pin Connections

### Transmitter
- nRF24L01:
  - CE → Pin 9
  - CSN → Pin 10
  - MOSI → Pin 11
  - MISO → Pin 12
  - SCK → Pin 13
- Controls:
  - Aileron → A0
  - Elevator → A1
  - Throttle 1 → A2
  - Throttle 2 → A3
  - Rudder → A4
  - Wheel Switch 1 → D2
  - Wheel Switch 2 → D3

### Receiver
- nRF24L01: (same as transmitter)
  - CE → Pin 9
  - CSN → Pin 10
  - MOSI → Pin 11
  - MISO → Pin 12
  - SCK → Pin 13
- Servos:
  - Left Aileron → Pin 8
  - Right Aileron → Pin 7
  - Left Motor → Pin 6
  - Right Motor → Pin 5
  - Elevator → Pin 4
  - Rudder → Pin 3
  - Nose Wheel → Pin 2
  - Gear Servo → Pin 0

## 🚀 Installation

1. Install required libraries:
   - RF24 (by TMRh20)
   - SPI (built into Arduino IDE)
   - Servo (built into Arduino IDE)

2. Upload the appropriate sketch:
   - `RC_Transmitter.ino` to the transmitter Arduino
   - `RC_Receiver.ino` to the receiver Arduino

3. Test the system:
   - Power up transmitter
   - Power up receiver
   - Check servo responses
   - Verify failsafe operation

## ⚙️ Configuration

### Radio Settings
- Channel: 108
- Data Rate: 1Mbps
- PA Level: Maximum
- CRC: 8-bit
- Auto Acknowledge: Disabled
- Address Pipe: 0xF9E8F0F0E1LL

### Control Ranges
- Servos: 1000-2000μs
- Motors: 1000-2100μs
- Digital channels: On/Off (1000/2000μs)

## 🔍 Troubleshooting

1. No response:
   - Check power to both units
   - Verify nRF24L01 connections
   - Confirm matching radio channel/pipe address

2. Erratic behavior:
   - Check nRF24L01 power supply stability
   - Verify antenna orientation
   - Reduce interference sources

3. Range issues:
   - Check antenna condition
   - Verify PA Level setting
   - Consider using nRF24L01+PA+LNA module

## 📄 License

This project is released under the MIT License.

## 🙏 Acknowledgments

- RF24 library by TMRh20
- Arduino Servo library contributors
- RC community for testing and feedback
