#include <Wire.h>
#include <MPU6050.h>
#include <SoftwareSerial.h>

SoftwareSerial BTSerial(3, 1); // RX, TX (Bluetooth)

MPU6050 mpu;  // MPU6050 sensor

int buzzerPin = 12;  // Buzzer connected to GPIO 12

// Threshold for avalanche detection (adjustable)
float threshold = 2.5;  // <-- Adjusted threshold for avalanche detection
float magnitude = 0;  // Declare magnitude outside the if block to make it accessible

void setup() {
  Serial.begin(9600);
  BTSerial.begin(9600);
  
  Wire.begin();
  mpu.initialize();
  
  pinMode(buzzerPin, OUTPUT);

  // Check if the MPU6050 is connected
  Serial.println("Checking MPU6050 connection...");
  if (!mpu.testConnection()) {
    Serial.println("❌ ERROR: Failed to connect to MPU6050!");
    while (1);  // Wait forever if sensor is not connected
  }

  Serial.println("✅ MPU6050 connected successfully!");
  BTSerial.println("Avalanche Alert System Initialized");
}

void loop() {
  int16_t ax, ay, az;

  // Read raw acceleration values
  mpu.getAcceleration(&ax, &ay, &az);

  // Check if readings are valid (not zero)
  if (ax == 0 && ay == 0 && az == 0) {
    Serial.println("❌ ERROR: No valid accelerometer data!");
  } else {
    // Normalize to 'g' units
    float accelX = ax / 16384.0;
    float accelY = ay / 16384.0;
    float accelZ = az / 16384.0;

    // Calculate magnitude
    magnitude = sqrt(accelX * accelX + accelY * accelY + accelZ * accelZ);

    // Print acceleration values
    Serial.print("Acceleration [g] -> X: ");
    Serial.print(accelX);
    Serial.print(" | Y: ");
    Serial.print(accelY);
    Serial.print(" | Z: ");
    Serial.print(accelZ);
    Serial.print(" | Magnitude: ");
    Serial.println(magnitude);
  }

  // Avalanche detection
  if (magnitude > threshold) {
    while (1) {
      // Activate buzzer
      tone(buzzerPin, 1000);  
      delay(1000);  
      noTone(buzzerPin);  
      
      // Send alert over Bluetooth
      BTSerial.println("⚠️ Avalanche Detected! Stay Safe!");
      
      // Print alert in Serial Monitor
      Serial.println("⚠️ Avalanche Detected! Stay Safe!");

      delay(1000);
    }
  }

  delay(100); // Short delay to avoid printing too fast
}
