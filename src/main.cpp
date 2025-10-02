#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

float setpointAngle = 0.0;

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
  Serial.println("ADXL345 ready!");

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

  Serial.print("Relative angle XY: ");
  Serial.println(relativeAngle);

  delay(50);
}
