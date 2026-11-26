# ESP32-S3 Labyrinth Robot

Embedded firmware for an ESP32-S3-based differential-drive robot, developed to investigate motor control, wheel odometry, distance sensing, and eventually hybrid classical/TinyML navigation.

The project is written in C++ using the Arduino framework and PlatformIO. It is a work in progress: the low-level components are being developed and tested individually before integration into an autonomous navigation system.

## Current status

**The active application in `src/main.cpp` is a two-sensor VL53L0X test.** It initializes the front and right distance sensors and reports their readings over the serial port approximately every 100 ms. The motor, encoder, and PI-controller modules are implemented, but their initialization and control loop are currently commented out in `main.cpp`.

| Subsystem | Status |
| --- | --- |
| Bidirectional, two-motor PWM driver | Implemented as a module; inactive in the current application |
| Quadrature encoder counting and speed estimation | Implemented as a module; inactive in the current application |
| Independent PI wheel-speed controllers | Implemented as a module; inactive in the current application |
| Front and right VL53L0X distance sensors | Active in the current application |
| Autonomous maze navigation | Planned |
| On-device TinyML inference | Planned |

## Hardware

- ESP32-S3 development board
- Two geared DC motors with quadrature encoders
- DRV8833 dual motor driver
- Two VL53L0X time-of-flight (ToF) sensors in the current setup
- Battery and regulated power supply

The PlatformIO environment targets `esp32-s3-devkitc-1` and specifies 16 MB flash and the `BOARD_HAS_PSRAM` build flag. Actual memory configuration depends on the board and hardware setup.

### GPIO assignments

These assignments come from `include/pins.h`.

| Signal | GPIO |
| --- | --- |
| Left encoder A / B | 17 / 18 |
| Right encoder A / B | 19 / 20 |
| Left motor IN1 / IN2 | 9 / 10 |
| Right motor IN3 / IN4 | 11 / 12 |
| I2C SDA / SCL | 4 / 5 |
| Front ToF XSHUT | 6 |
| Right ToF XSHUT | 7 |

Pins for three additional ToF sensors are defined in `pins.h`, but those sensors are not used by the current firmware. **GPIO19 and GPIO20 overlap with the ESP32-S3 native USB pins**, which may matter depending on the USB connection used.

## Firmware modules

| File | Responsibility |
| --- | --- |
| `src/main.cpp` | Application entry point; currently runs the ToF sensor test |
| `src/motor.cpp` | Signed motor commands through 20 kHz, 8-bit PWM |
| `src/encoder.cpp` | Interrupt-based X4 quadrature counting and signed speed in counts/s |
| `src/controller.cpp` | Separate PI speed controllers, with integral and output limits |
| `src/tof.cpp` | Two VL53L0X sensors on one I2C bus, initialized via XSHUT |
| `src/test_profile.cpp` | Step-like and sinusoidal speed reference generation for experiments |

Both ToF sensors share the same I2C bus. During initialization, the firmware assigns `0x30` to the right sensor and `0x31` to the front sensor. Failed sensor initialization is reported over serial.

## Build and run

### Requirements

- Visual Studio Code with the PlatformIO extension, **or** PlatformIO Core (CLI)
- An ESP32-S3 board compatible with the configured PlatformIO target
- A USB connection for firmware upload and serial output

Clone the repository:

```bash
git clone https://github.com/ZoltanHuszti/esp32-s3-labyrinth-robot.git
cd esp32-s3-labyrinth-robot
```

Build, upload, and open the serial monitor using the PlatformIO tasks in VS Code, or run:

```bash
pio run
pio run -t upload
pio device monitor -b 115200
```

**Port configuration:** the current `platformio.ini` explicitly sets `upload_port = COM3` and `monitor_port = COM3`, which are Windows-specific. Adjust or remove these settings for your computer (especially on Linux) before uploading or monitoring.

The current firmware prints front and right distances in millimeters. A sensor that failed initialization returns a placeholder value of `9999`; timeout flags are also reported when detected. These values should not be interpreted as valid distance measurements.

## Repository structure

```text
esp32-s3-labyrinth-robot/
├── analysis/                 # Python analysis scripts (currently placeholders)
├── docs/
│   ├── experiments/         # Experiment reports (currently placeholders)
│   └── figures/
│       ├── motor-control/
│       └── power-supply/
├── include/                  # Firmware headers and pin definitions
├── lib/                      # PlatformIO project libraries
├── recordings/
│   ├── motor-dynamics/
│   │   ├── encoder-measurements/
│   │   ├── sawtooth-wave-response/
│   │   ├── sinusoidal-response/
│   │   └── step-response/
│   └── power-supply/
│       ├── motor-startup/
│       └── steady-state/
├── src/                      # Firmware source files
├── test/                     # PlatformIO test directory
├── platformio.ini
└── README.md
```

The `recordings/` directories organize raw experimental data by the purpose of the test. **A directory name does not imply that a corresponding experiment has already been performed**; some directories are currently empty. The figures under `docs/figures/` are from earlier experimental work. The Python files in `analysis/` and the reports in `docs/experiments/` have not yet been implemented.

## Experimental work

Previous development work has included motor-speed and PI-control tests using encoder feedback, step-like and sinusoidal speed references, and battery/buck-converter voltage observations during motor operation. The old serial recordings do not consistently include the full test configuration, so they should not be treated as a standardized or fully reproducible dataset.

A planned measurement subsystem will provide:

- Consistent sample timestamps from the microcontroller
- Machine-readable measurement records (CSV)
- Separate experiment metadata, such as controller gains, reference signal, sampling interval, hardware configuration, and firmware revision (JSON)
- Python capture and plotting tools

This measurement pipeline is **not implemented yet**.

## Planned development

- Re-enable and integrate motor control, encoder feedback, and ToF sensing
- Validate wheel-speed regulation and characterize motor behavior under load
- Implement repeatable measurement and logging workflows
- Add odometry and classical maze-navigation logic
- Investigate TinyML-based state estimation, sensor processing, and fault detection
- Compare embedded behavior with the Python robot simulator

**Project status: active development; autonomous navigation is not yet implemented.**