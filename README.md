# Nano 33 IoT - Six Axis IMU Test

A simple Arduino sketch to test and display readings from the LSM6DS3 six-axis IMU (3-axis accelerometer + 3-axis gyroscope) on the Arduino Nano 33 IoT board.

## Features

- Real-time sensor readings with in-place updates (no scrolling)
- Decimal-aligned output for easy reading
- Accelerometer readings in g (gravity units)
- Gyroscope readings in degrees per second
- Fast 100ms update rate
- ANSI terminal support for clean display

## Hardware Requirements

- Arduino Nano 33 IoT
- USB cable for power and serial communication

## Software Requirements

- Arduino IDE or arduino-cli
- Arduino_LSM6DS3 library (v1.0.3 or later)
- Arduino SAMD board support

## Installation

### Using arduino-cli

```bash
# Install SAMD board support
arduino-cli core install arduino:samd

# Install required library
arduino-cli lib install Arduino_LSM6DS3

# Compile the sketch
arduino-cli compile --fqbn arduino:samd:nano_33_iot nano33_imu_test

# Upload to board
arduino-cli upload -p /dev/ttyACM0 --fqbn arduino:samd:nano_33_iot nano33_imu_test

# Monitor serial output
arduino-cli monitor -p /dev/ttyACM0 -c baudrate=9600
```

### Using Arduino IDE

1. Install board support: Tools → Board → Boards Manager → "Arduino SAMD Boards"
2. Install library: Sketch → Include Library → Manage Libraries → "Arduino_LSM6DS3"
3. Open `nano33_imu_test.ino`
4. Select board: Tools → Board → Arduino SAMD → Arduino Nano 33 IoT
5. Select port: Tools → Port → (your board's port)
6. Upload the sketch
7. Open Serial Monitor at 9600 baud

## Usage

Once uploaded, open the serial monitor at 9600 baud. You'll see:

```
Arduino Nano 33 IoT - IMU Test
================================
Accelerometer sample rate = 104.00 Hz
Gyroscope sample rate = 104.00 Hz

Starting sensor readings...

Accelerometer (g): X=   -0.012 | Y=    0.034 | Z=    0.998
Gyroscope (°/s):   X=    0.123 | Y=   -0.456 | Z=    0.012
```

The display updates in place every 100ms with decimal-aligned columns.

### Testing the Sensor

- **Accelerometer**: Tilt the board in different directions
  - When flat and level, Z should read close to 1.0g (gravity)
  - Tilt forward/back to see Y axis change
  - Tilt left/right to see X axis change

- **Gyroscope**: Rotate the board
  - Spin around Z axis (yaw) to see Z values change
  - Rotate around Y axis (pitch) to see Y values change
  - Rotate around X axis (roll) to see X values change

## Code Structure

- `setup()`: Initializes serial communication and IMU sensor
- `formatFloat()`: Helper function to format numbers with padding for alignment
- `loop()`: Reads sensors and displays formatted output with ANSI cursor control

## Configuration

You can modify these parameters in the code:

- **Update rate**: Change `delay(100)` at the end of `loop()` (in milliseconds)
- **Decimal precision**: Modify the precision parameter in `formatFloat()` calls
- **Column width**: Adjust the width parameter in `formatFloat()` calls

## Troubleshooting

**"Failed to initialize IMU!"**
- Make sure you're using an Arduino Nano 33 IoT (not Nano or Nano Every)
- The LSM6DS3 sensor is built into the Nano 33 IoT board

**Numbers not displaying**
- Ensure you're using the latest version with the `formatFloat()` function
- Some SAMD boards don't support `sprintf()` with floats

**Output scrolling instead of updating in place**
- Your terminal may not support ANSI escape codes
- Try a different terminal emulator

## License

This is free and unencumbered software released into the public domain.

## Acknowledgments

- Uses the Arduino_LSM6DS3 library by Arduino
- Designed for the Arduino Nano 33 IoT board
