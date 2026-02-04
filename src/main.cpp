#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>


#define ADXL345_CS_PIN 5

Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified(18, 19, 23, ADXL345_CS_PIN, 12345);

void displaySensorDetails(void) {
  sensor_t sensor;
  accel.getSensor(&sensor);
  Serial.println("------------------------------------");
  Serial.print  ("Sensor:       "); Serial.println(sensor.name);
  Serial.print  ("Driver Ver:   "); Serial.println(sensor.version);
  Serial.print  ("Max Value:    "); Serial.print(sensor.max_value); Serial.println(" m/s^2");
  Serial.print  ("Min Value:    "); Serial.print(sensor.min_value); Serial.println(" m/s^2");
  Serial.print  ("Resolution:   "); Serial.print(sensor.resolution); Serial.println(" m/s^2");
  Serial.println("------------------------------------");
}

void setup(void) {
  Serial.begin(115200);
  
  while (!Serial) delay(10); 

  Serial.println("Khoi dong ADXL345 qua SPI...");

if(!accel.begin()) {
    Serial.println("LOI: Khong tim thay ADXL345.");
    Serial.println("1. Kiem tra lai day SDA/SCL (I2C) hoac MOSI/MISO (SPI).");
    Serial.println("2. Kiem tra xem da noi nguon 3.3V/5V chua.");
    Serial.println("3. Neu dung I2C, hay thu dia chi 0x53 hoac 0x1D.");
    while(1);
}

  accel.setRange(ADXL345_RANGE_16_G);
  
  displaySensorDetails();
}

void loop(void) {
  sensors_event_t event; 
  accel.getEvent(&event);

  Serial.print("X: "); Serial.print(event.acceleration.x); Serial.print("  ");
  Serial.print("Y: "); Serial.print(event.acceleration.y); Serial.print("  ");
  Serial.print("Z: "); Serial.print(event.acceleration.z); Serial.print("  ");
  Serial.println("m/s^2");
  
  delay(200);
}