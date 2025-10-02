#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>

Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(12345);

void setup() {
  Serial.begin(115200);
  delay(1000);

  Wire.begin(21, 22);        // SDA=21, SCL=22 for ESP32 Dev Board
  Wire.setClock(100000);     // standard 100 kHz

  if (!accel.begin()) {
    Serial.println("Ooops, no ADXL345 detected ... Check wiring!");
    while (1) delay(1000);
  }

  accel.setRange(ADXL345_RANGE_2_G);
  accel.setDataRate(ADXL345_DATARATE_100_HZ);
  Serial.println("ADXL345 ready!");
}

void loop() {
  sensors_event_t event;
  accel.getEvent(&event);

  Serial.print("X: "); Serial.print(event.acceleration.x);
  Serial.print(" m/s^2, Y: "); Serial.print(event.acceleration.y);
  Serial.print(" m/s^2, Z: "); Serial.print(event.acceleration.z);
  Serial.println(" m/s^2");

  delay(50);
}
