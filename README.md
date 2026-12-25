# Air Mouse using ESP32-C3 and MPU6050

Motion-controlled wireless mouse using ESP32-C3 and MPU6050.

<p align="center">
  <img width="400" alt="Air Mouse photo 1" src="https://github.com/user-attachments/assets/482541ec-0b46-436d-a484-8082630412a3" />
</p>

## Features
- Cursor control using hand motion
- Long press the joystick to enter scroll mode, then move it up or down to scroll. And when again pressed long(2-3sec) will go back in normal mouse mode.
- Wireless Bluetooth connection
- Rechargeable battery
- Custom PCB

## Components
| Component | Purpose |
|---|---|
| ESP32-C3 Mini | Main controller and Bluetooth |
| MPU6050 | Motion sensing |
| Joystick | Scrolling || Long press for scroll mode, up/down to scroll |
| Custom PCB | Connects the components |
| Battery | Portable power |
| Charging module | Recharges the battery |

## How It Works
1. The MPU6050 senses your hand movement.
2. The ESP32-C3 converts the sensor data into cursor movement.
3. The movement is sent to the computer over Bluetooth.
4.  ## Scroll Mode
1. Long press(2-3sec) the joystick button to enter scroll mode.
2. Push the joystick up to scroll up.
3. Push it down to scroll down.

## Getting Started
1. Open the code from the `code` folder in the Arduino IDE.
2. Install the required libraries.
3. Select your ESP32-C3 board and upload the code.
4. Pair the Air Mouse with your computer over Bluetooth.

## Gallery
<p align="center">
  <img width="420" alt="Air Mouse photo 2" src="https://github.com/user-attachments/assets/fdb383fc-e4ae-40e5-9705-0a17e9116fa9" />
  <img width="260" alt="Air Mouse photo 3" src="https://github.com/user-attachments/assets/36949d2b-00ec-486f-bed0-2ff3d31cc939" />
</p>
