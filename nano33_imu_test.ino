/*
  Nano 33 IoT - Six Axis IMU Test

  Tests the LSM6DS3 IMU (3-axis accelerometer + 3-axis gyroscope)
  on the Arduino Nano 33 IoT board.

  Outputs sensor readings to Serial Monitor.

  Hardware:
  - Arduino Nano 33 IoT

  Library Required:
  - Arduino_LSM6DS3 (install via Library Manager or arduino-cli)
*/

#include <Arduino_LSM6DS3.h>

void setup() {
  Serial.begin(9600);
  while (!Serial);  // Wait for serial connection

  Serial.println("Arduino Nano 33 IoT - IMU Test");
  Serial.println("================================");

  // Initialize IMU
  if (!IMU.begin()) {
    Serial.println("Failed to initialize IMU!");
    while (1);  // Halt if IMU initialization fails
  }

  Serial.print("Accelerometer sample rate = ");
  Serial.print(IMU.accelerationSampleRate());
  Serial.println(" Hz");

  Serial.print("Gyroscope sample rate = ");
  Serial.print(IMU.gyroscopeSampleRate());
  Serial.println(" Hz");

  Serial.println();
  Serial.println("Starting sensor readings...");
  Serial.println();
}

// Helper function to format float with padding
String formatFloat(float value, int width, int precision) {
  String result = String(value, precision);
  while (result.length() < width) {
    result = " " + result;
  }
  return result;
}

void loop() {
  float accelX, accelY, accelZ;
  float gyroX, gyroY, gyroZ;

  // Read accelerometer data (if available)
  if (IMU.accelerationAvailable()) {
    IMU.readAcceleration(accelX, accelY, accelZ);
  }

  // Read gyroscope data (if available)
  if (IMU.gyroscopeAvailable()) {
    IMU.readGyroscope(gyroX, gyroY, gyroZ);
  }

  // Move cursor up 2 lines and print updated values
  Serial.print("\033[2A");  // ANSI: Move cursor up 2 lines

  // Print accelerometer line with aligned decimals
  Serial.print("Accelerometer (g): X=");
  Serial.print(formatFloat(accelX, 8, 3));
  Serial.print(" | Y=");
  Serial.print(formatFloat(accelY, 8, 3));
  Serial.print(" | Z=");
  Serial.print(formatFloat(accelZ, 8, 3));
  Serial.println("     ");

  // Print gyroscope line with aligned decimals
  Serial.print("Gyroscope (°/s):   X=");
  Serial.print(formatFloat(gyroX, 8, 3));
  Serial.print(" | Y=");
  Serial.print(formatFloat(gyroY, 8, 3));
  Serial.print(" | Z=");
  Serial.print(formatFloat(gyroZ, 8, 3));
  Serial.println("     ");

  delay(100);  // Update every 100ms
}
