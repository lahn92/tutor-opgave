//https://arduino.esp8266.com/stable/package_esp8266com_index.json
//https://github.com/ambiot/amb1_arduino/raw/master/Arduino_package/package_realtek.com_ameba1_index.json
//https://github.com/ambiot/ambd_arduino/raw/master/Arduino_package/package_realtek.com_amebad_index.json
//https://raw.githubusercontent.com/mikaelpatel/Cosa/master/package_cosa_index.json
//https://www.pjrc.com/teensy/package_teensy_index.json

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

float setpointAngle = 0.0;
const int SERVO_PIN = 13;      // GPIO connected to servo signal
const int LEDC_CHANNEL = 0;
const int LEDC_FREQ = 50;     // 50 Hz for hobby servo
const int LEDC_RES = 16;      // 16-bit resolution

// --- Convert angle (0-180°) to LEDC duty cycle ---
uint32_t angleToDuty(float angle) {
  float pulseMs = map(angle, 0, 180, 500, 2500) / 1.0; // in µs
  return (uint32_t)((pulseMs / 20000.0) * 65535);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Wire.begin(21, 22);        // SDA=21, SCL=22
  Wire.setClock(100000);

  if (!accel.begin()) {
    Serial.println("Ooops, no ADXL345 detected ... Check wiring!");
    while (1) delay(1000);
  }

  accel.setRange(ADXL345_RANGE_2_G);
  accel.setDataRate(ADXL345_DATARATE_100_HZ);
  Serial.println("ADXL345 ready!");

    // --- Initialize LEDC for servo ---
  ledcSetup(LEDC_CHANNEL, LEDC_FREQ, LEDC_RES);
  ledcAttachPin(SERVO_PIN, LEDC_CHANNEL);

  // --- Center servo first ---
  ledcWrite(LEDC_CHANNEL, angleToDuty(90)); // 90° = center
  Serial.println("Centering servo...");
  delay(1000); // wait 1s for servo to move

  // Take a single sample for the starting angle
  sensors_event_t event;
  accel.getEvent(&event);
  setpointAngle = atan2(event.acceleration.y, event.acceleration.x) * 180.0 / PI;
  Serial.print("Starting angle (setpoint): ");
  Serial.println(setpointAngle);
}

void loop() {
  sensors_event_t event;
  accel.getEvent(&event);

  float currentAngle = atan2(event.acceleration.y, event.acceleration.x) * 180.0 / PI;
  float relativeAngle = currentAngle - setpointAngle;

  float servoAngle = 90 - relativeAngle;  // 90 = level
  if (servoAngle < 0) servoAngle = 0;
  if (servoAngle > 180) servoAngle = 180;

  ledcWrite(LEDC_CHANNEL, angleToDuty(servoAngle));

  Serial.print("Relative angle: ");
  Serial.print(relativeAngle);
  Serial.print("  Servo angle: ");
  Serial.println(servoAngle);

  delay(10);
}
