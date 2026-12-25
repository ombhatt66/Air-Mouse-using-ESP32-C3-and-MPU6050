#include <Wire.h>
#include <HijelHID_BLEMouse.h>

HijelBLEMouse mouse("Air Mouse", "DIY Project");

#define SDA_PIN 8
#define SCL_PIN 9
#define MPU_ADDR 0x68

#define JOY_X 0
#define JOY_Y 1
#define JOY_SW 3

#define LED_PIN 4

float tiltSensitivity = 0.20;
float joystickSensitivity = 8.0;
float gyroDeadZone = 2.5;

int joyCenterX = 2048;
int joyCenterY = 2048;
int joyDeadZone = 300;

float gyroBiasX = 0;
float gyroBiasY = 0;

float avgDx = 0;
float avgDy = 0;

bool scrollMode = false;
bool buttonWasDown = false;
bool longPressHandled = false;

unsigned long buttonPressStart = 0;
const unsigned long LONG_PRESS_TIME = 750;

unsigned long lastLedToggle = 0;
bool ledState = false;
const unsigned long LED_BLINK_INTERVAL = 500;

const int MAX_SCROLL_AMOUNT = 3;
const int SCROLL_DEAD_ZONE = 450;

int readAnalogAverage(int pin) {
  long total = 0;

  for (int i = 0; i < 8; i++) {
    total += analogRead(pin);
    delayMicroseconds(300);
  }

  return total / 8;
}

int16_t read16(byte reg) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);

  if (Wire.endTransmission(false) != 0) {
    return 0;
  }

  Wire.requestFrom(MPU_ADDR, (byte)2);

  if (Wire.available() < 2) {
    return 0;
  }

  uint8_t hi = Wire.read();
  uint8_t lo = Wire.read();

  return (int16_t)((hi << 8) | lo);
}

void writeMPU(byte reg, byte value) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

void calibrateGyro() {
  long sumX = 0;
  long sumY = 0;

  Serial.println("Keep IMU still...");
  delay(1500);

  for (int i = 0; i < 500; i++) {
    sumX += read16(0x43);
    sumY += read16(0x45);
    delay(3);
  }

  gyroBiasX = sumX / 500.0;
  gyroBiasY = sumY / 500.0;

  Serial.println("Gyro calibrated.");
}

void calibrateJoystick() {
  long sumX = 0;
  long sumY = 0;

  Serial.println("Keep joystick centered...");
  delay(1000);

  for (int i = 0; i < 100; i++) {
    sumX += readAnalogAverage(JOY_X);
    sumY += readAnalogAverage(JOY_Y);
    delay(5);
  }

  joyCenterX = sumX / 100;
  joyCenterY = sumY / 100;

  Serial.print("Joystick center X: ");
  Serial.println(joyCenterX);

  Serial.print("Joystick center Y: ");
  Serial.println(joyCenterY);
}

void setup() {
  Serial.begin(115200);

  analogReadResolution(12);

  pinMode(JOY_X, INPUT);
  pinMode(JOY_Y, INPUT);
  pinMode(JOY_SW, INPUT_PULLUP);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);

  writeMPU(0x6B, 0x00);
  delay(100);

  writeMPU(0x1B, 0x08);
  delay(100);

  calibrateGyro();
  calibrateJoystick();

  mouse.begin();

  Serial.println("Om's Air Mouse ready.");
  Serial.println("Short press: left click");
  Serial.println("Hold 750 ms: toggle scroll mode");
  Serial.println("Disconnected: blinking LED");
  Serial.println("Connected: steady LED");
}

void loop() {
  bool connected = mouse.isPaired();

  // LED status
  if (connected) {
    ledState = true;
    digitalWrite(LED_PIN, HIGH);
  } else if (millis() - lastLedToggle >= LED_BLINK_INTERVAL) {
    lastLedToggle = millis();
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState ? HIGH : LOW);
  }

  bool buttonDown = (digitalRead(JOY_SW) == LOW);

  if (buttonDown && !buttonWasDown) {
    buttonPressStart = millis();
    longPressHandled = false;
  }

  if (buttonDown &&
      !longPressHandled &&
      millis() - buttonPressStart >= LONG_PRESS_TIME) {

    scrollMode = !scrollMode;
    longPressHandled = true;

    avgDx = 0;
    avgDy = 0;

    Serial.println(
      scrollMode ? "SCROLL MODE ON" : "CURSOR MODE ON"
    );
  }

  if (!buttonDown && buttonWasDown && !longPressHandled) {
    if (connected) {
      mouse.click(MouseButton::Left, 25);
    }
  }

  if (!buttonDown) {
    longPressHandled = false;
  }

  buttonWasDown = buttonDown;

  if (!connected) {
    delay(10);
    return;
  }

  int rawX = readAnalogAverage(JOY_X);
  int rawY = readAnalogAverage(JOY_Y);

  int joyX = rawX - joyCenterX;
  int joyY = rawY - joyCenterY;

  if (scrollMode) {
    if (abs(joyX) > SCROLL_DEAD_ZONE) {
      int amount = abs(joyX) - SCROLL_DEAD_ZONE;

      int scrollAmount = map(
        amount,
        0,
        2048 - SCROLL_DEAD_ZONE,
        1,
        MAX_SCROLL_AMOUNT
      );

      scrollAmount = constrain(
        scrollAmount, 1, MAX_SCROLL_AMOUNT
      );

      if (joyX < 0) {
        mouse.scroll(-scrollAmount);
      } else {
        mouse.scroll(scrollAmount);
      }
    }

    delay(60);
    return;
  }

  float gx = (read16(0x43) - gyroBiasX) / 65.5;
  float gy = (read16(0x45) - gyroBiasY) / 65.5;

  if (abs(gx) < gyroDeadZone) gx = 0;
  if (abs(gy) < gyroDeadZone) gy = 0;

  float tiltX = -gy * tiltSensitivity;
  float tiltY =  gx * tiltSensitivity;

  float stickX = 0;
  float stickY = 0;

  if (abs(joyY) > joyDeadZone) {
    stickX = ((float)joyY / 2048.0) * joystickSensitivity;
  }

  if (abs(joyX) > joyDeadZone) {
    stickY = -((float)joyX / 2048.0) * joystickSensitivity;
  }

  float dx = tiltX + stickX;
  float dy = tiltY + stickY;

  avgDx = (avgDx * 4.0 + dx) / 5.0;
  avgDy = (avgDy * 4.0 + dy) / 5.0;

  int moveX = constrain((int)avgDx, -25, 25);
  int moveY = constrain((int)avgDy, -25, 25);

  if (moveX != 0 || moveY != 0) {
    mouse.move(moveX, moveY);
  }

  delay(10);
}
