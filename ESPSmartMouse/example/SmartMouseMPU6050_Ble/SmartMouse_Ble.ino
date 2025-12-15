#include <BleMouse.h>
#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;
BleMouse bleMouse("ESP32 MPU6050 Mouse", "ESP32", 100);

#define BUTTON_PIN 25

// tuning
#define THRESH_ON  0.65
#define THRESH_OFF 0.4
#define STEP       5

float smoothX = 0;
float smoothY = 0;
float ALPHA = 0.15;

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  Wire.begin(21, 22);
  mpu.initialize();

  if (!mpu.testConnection()) {
    Serial.println("MPU6050 failed");
    while (1);
  }

  bleMouse.begin();
  Serial.println("Waiting for BLE connection...");
}

void loop() {
  if (!bleMouse.isConnected()) {
    delay(10);
    return;
  }

  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);

  float x = ax / 16384.0;
  float y = ay / 16384.0;

  int targetDx = 0;
  int targetDy = 0;

  if (x > THRESH_ON)        targetDx = STEP;
  else if (x < -THRESH_ON) targetDx = -STEP;
  else if (abs(x) < THRESH_OFF) targetDx = 0;

  if (y > THRESH_ON)        targetDy = STEP;
  else if (y < -THRESH_ON) targetDy = -STEP;
  else if (abs(y) < THRESH_OFF) targetDy = 0;

  smoothX = ALPHA * targetDx + (1 - ALPHA) * smoothX;
  smoothY = ALPHA * targetDy + (1 - ALPHA) * smoothY;

  if (abs(smoothX) > 1 || abs(smoothY) > 1) {
    bleMouse.move((int)smoothX, (int)smoothY);
  }

  if (digitalRead(BUTTON_PIN) == LOW) {
    bleMouse.click(MOUSE_LEFT);
    delay(200); 
  }

  delay(5); 
}
