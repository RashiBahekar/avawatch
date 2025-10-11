#include <Wire.h>
#include <MPU6050.h>
#include <SoftwareSerial.h>

MPU6050 mpu;
SoftwareSerial BT(10, 11);  // RX | TX (HC-05 TX → 10, RX → 11)

int16_t ax, ay, az;
float magnitude;

void setup() {
  Wire.begin();
  Serial.begin(9600);
  BT.begin(9600);

  Serial.println("Initializing MPU6050...");
  mpu.initialize();

  if (mpu.testConnection()) {
    Serial.println("MPU6050 connected successfully!");
    BT.println("Bluetooth Connected: Avalanche Detector Ready!");
  } else {
    Serial.println("MPU6050 connection failed!");
    BT.println("Sensor Error!");
    while (1);
  }

  delay(2000);
}

void loop() {
  mpu.getAcceleration(&ax, &ay, &az);

  // Convert to g (divide by 16384 as per MPU6050 datasheet)
  float fax = ax / 16384.0;
  float fay = ay / 16384.0;
  float faz = az / 16384.0;

  magnitude = sqrt(fax * fax + fay * fay + faz * faz);

  // ⚡ High sensitivity threshold
  if (magnitude > 1.2) {
    Serial.println("⚠️ Avalanche Detected!");
    Serial.print("Magnitude: ");
    Serial.print(magnitude);
    Serial.println(" g");

    // Dummy coordinates (replace with GPS values if added later)
    float latitude = 27.3321;
    float longitude = 88.6122;

    BT.println("⚠️ Avalanche Detected!");
    BT.print("Coordinates: ");
    BT.print(latitude, 4);
    BT.print(", ");
    BT.println(longitude, 4);
    BT.print("Magnitude: ");
    BT.print(magnitude, 2);
    BT.println(" g");
    BT.println("-------------------");

    delay(5000);  // Avoid spam
  }

  delay(500);
}
