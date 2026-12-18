
# ESP32-S3 Labyrinth Robot

Embedded firmware for an ESP32-S3-based differential-drive robot, developed to investigate motor control, wheel odometry, distance sensing, and eventually classical and TinyML-based autonomous maze navigation.

The project is written in C++ using the Arduino framework, PlatformIO, and FreeRTOS.

## Project Status

**December 2026 — FreeRTOS refactor implemented.**

The current firmware integrates three FreeRTOS tasks:

- `ToFTask` — distance sensor acquisition
- `NavigationTask` — sensor data processing and motor command generation
- `MotorControlTask` — encoder feedback and PI wheel-speed control

The tasks communicate through FreeRTOS queues.

The complete application compiles and links successfully using PlatformIO. However, **the refactored firmware has not yet been validated on the physical robot**.

The `NavigationTask` currently sends zero target speeds. Autonomous navigation will be implemented separately as part of the diploma thesis.

| Subsystem | Status |
|---|---|
| DRV8833 motor driver | Implemented |
| Quadrature encoder counting | Implemented using GPIO interrupts |
| PI wheel-speed controllers | Implemented |
| Front and right VL53L0X sensors | Implemented |
| FreeRTOS architecture | Implemented, runtime validation pending |
| Wheel odometry | Planned |
| Autonomous maze navigation | Planned |
| Five-sensor ToF configuration | Planned |
| TinyML inference | Planned |

## Hardware

- **Microcontroller:** ESP32-S3-WROOM-1-N16R8, 16 MB Flash, 8 MB PSRAM
- **Motor driver:** DRV8833 dual H-bridge
- **Motors:** Two N20 geared DC motors
- **Feedback:** Quadrature encoders
- **Distance sensors:** VL53L0X time-of-flight sensors
- **Power supply:** 2S LiPo battery with DC-DC regulation

Currently, two VL53L0X sensors are integrated into the firmware. The final configuration is planned to use five sensors.

### GPIO Assignments

GPIO assignments are defined in `include/pins.h`.

| Signal | GPIO |
|---|---|
| Left encoder A / B | 17 / 18 |
| Right encoder A / B | 19 / 20 |
| Left motor IN1 / IN2 | 9 / 10 |
| Right motor IN3 / IN4 | 11 / 12 |
| I2C SDA / SCL | 4 / 5 |
| Front ToF XSHUT | 6 |
| Right ToF XSHUT | 7 |
| Additional ToF XSHUT pins | 8 / 13 / 14 |

The two active ToF sensors share an I2C bus. During initialization, the right sensor is assigned address `0x30` and the front sensor `0x31`.

**Note:** GPIO19 and GPIO20 overlap with the ESP32-S3 native USB pins. This must be considered during hardware validation.

## FreeRTOS Architecture

The application is divided into three tasks with separate responsibilities.

### Task Configuration

| Task | Priority | Activation | Period / Timeout |
|---|---|---|---|
| `ToFTask` | 1 | Periodic | 100 ms |
| `NavigationTask` | 1 | Event-driven, waits for ToF data | 300 ms timeout |
| `MotorControlTask` | 2 | Periodic | 25 ms |

Each task is configured with a 4096-byte stack allocation using `xTaskCreate()`.

The periodic tasks use `vTaskDelayUntil()`, while the navigation task waits for incoming sensor data using `xQueueReceive()`.

### Communication

Three queues connect the tasks:

| Queue | Message type | Length |
|---|---|---|
| `tofQueue` | `ToFData` | 1 |
| `encoderSnapshotQueue` | `EncoderSnapshot` | 1 |
| `motorCommandQueue` | `MotorCommand` | 1 |

Each queue holds the most recent measurement or command rather than a history of values.

Producers use `xQueueOverwrite()` to replace the previous entry.

The navigation task reads the latest encoder snapshot using `xQueuePeek()`. The motor control task receives commands without blocking its periodic execution.

### Data Flow

```mermaid
flowchart TD
    S["VL53L0X Sensors"] --> T["ToFTask<br/>100 ms | Priority 1"]
    T --> QT["tofQueue"]
    QT --> N["NavigationTask<br/>Priority 1"]

    E["Wheel Encoders"] --> M["MotorControlTask<br/>25 ms | Priority 2"]
    M --> QE["encoderSnapshotQueue"]
    QE --> N

    N --> QC["motorCommandQueue"]
    QC --> M

    M --> C["PI Controllers"]
    C --> D["DRV8833 Motor Driver"]
    D --> W["DC Motors"]
```

### Motor Control

The `MotorControlTask` performs the following operations:

1. Read cumulative encoder counts.
2. Publish the latest `EncoderSnapshot`.
3. Read the latest `MotorCommand`.
4. Check the command timestamp.
5. Calculate measured wheel speeds.
6. Execute the PI controllers.
7. Update motor PWM outputs.

The control loop measures the actual elapsed time between iterations instead of assuming an exact 25 ms period.

The motor command timeout is currently configured to 300 ms.

The current implementation also stops the motors and resets the PI controllers when both target speeds are zero.

This behavior requires validation on the physical robot.

### Navigation Interface

The `NavigationTask`:

1. Waits for new ToF data.
2. Checks validity and measurement age.
3. Reads the latest encoder snapshot.
4. Publishes a motor command.

The navigation algorithm itself is intentionally not implemented yet.

Currently, the task publishes zero target speeds so that the FreeRTOS communication architecture can be developed independently of the diploma thesis navigation algorithms.

## Firmware Modules

| Module | Responsibility |
|---|---|
| `main.cpp` | Hardware initialization, queues, task creation |
| `tof.cpp` | VL53L0X sensor driver |
| `tof_task.cpp` | Periodic distance acquisition |
| `navigation_task.cpp` | Sensor processing and motor command generation |
| `motor_control_task.cpp` | Periodic motor control |
| `motor.cpp` | Motor PWM and direction control |
| `encoder.cpp` | Quadrature encoder counting and speed estimation |
| `controller.cpp` | Independent PI wheel-speed controllers |
| `test_profile.cpp` | Reference signal generation for earlier experiments |
| `rtos_config.h` | RTOS periods and timeout constants |

The task-specific headers and message structures are located in `include/`.

## Repository Structure

```mermaid
flowchart TD
    R["esp32-s3-labyrinth-robot"]

    R --> SRC["src/<br/>Firmware source files"]
    R --> INC["include/<br/>Headers and message structures"]
    R --> DOC["docs/<br/>Technical documentation"]
    R --> REC["recordings/<br/>Experimental measurements"]
    R --> ANA["analysis/<br/>Python analysis tools"]
    R --> LIB["lib/<br/>Local libraries"]
    R --> TEST["test/<br/>PlatformIO tests"]
    R --> PIO["platformio.ini"]
    R --> README["README.md"]
    R --> TODO["TODO.md"]

    DOC --> EXP["experiments/"]
    DOC --> FIG["figures/"]

    FIG --> MOTORFIG["motor-control/"]
    FIG --> POWERFIG["power-supply/"]

    REC --> DYN["motor-dynamics/"]
    REC --> POWER["power-supply/"]

    DYN --> ENC["encoder-measurements/"]
    DYN --> STEP["step-response/"]
    DYN --> SIN["sinusoidal-response/"]
    DYN --> SAW["sawtooth-wave-response/"]

    POWER --> START["motor-startup/"]
    POWER --> STEADY["steady-state/"]
```

The `recordings/` directories organize experimental data. Some directories may be empty.

The Python files in `analysis/` are currently placeholders for a planned measurement and analysis pipeline.

## Previous Experimental Work

Before the FreeRTOS integration, individual subsystems were investigated experimentally.

### Motor Control

The motor control experiments included:

- Quadrature encoder feedback
- PI controller tuning
- Step-response measurements
- Sinusoidal reference tracking
- Motor direction changes

The previous experiments were conducted with the robot wheels unloaded.

Documentation and figures:

- [Motor control experiments](docs/experiments/motor-control.md)
- [Motor control figures](docs/figures/motor-control/)

### Power Supply

Previous measurements investigated:

- Battery voltage during motor operation
- DC-DC converter output voltage
- Voltage behavior during motor startup
- Supply stability under changing motor load

Documentation and figures:

- [Power supply experiments](docs/experiments/power-supply.md)
- [Power supply figures](docs/figures/power-supply/)

These experiments are preliminary engineering measurements. The historical recordings do not consistently contain every configuration parameter required for fully reproducible testing.

## Measurement and Analysis Pipeline

A future measurement subsystem is planned to provide:

- Microcontroller-based timestamps
- CSV measurement logging
- JSON experiment metadata
- Controller gain and test configuration recording
- Python-based data analysis and visualization

The `analysis/` directory contains the initial structure for these tools, but the complete pipeline is not implemented yet.

## Build and Upload

### Requirements

- Visual Studio Code with the PlatformIO extension, or PlatformIO Core
- ESP32-S3-compatible development board
- USB connection for firmware upload

Clone the repository:

```bash
git clone https://github.com/ZoltanHuszti/esp32-s3-labyrinth-robot.git
cd esp32-s3-labyrinth-robot
```

Compile the firmware:

```bash
pio run
```

Upload to the board:

```bash
pio run -t upload
```

Open the serial monitor:

```bash
pio device monitor -b 115200
```

The serial communication baud rate is 115200.

The `platformio.ini` configuration targets the `esp32-s3-devkitc-1` environment with settings intended for 16 MB Flash and 8 MB PSRAM.

These settings should be verified against the physical board.

## Planned Development

### RTOS Validation

- Validate task startup and execution on hardware.
- Measure actual task execution times and scheduling jitter.
- Verify queue communication and data freshness.
- Test missing or stale command handling.
- Measure stack and heap usage.
- Improve partial initialization failure handling.

### Sensor System

- Expand the system to five VL53L0X sensors.
- Implement per-sensor validity and timestamps.
- Investigate non-blocking sensor acquisition.
- Improve timeout and I2C error recovery.

### Encoder System

- Replace GPIO interrupt counting with ESP32-S3 PCNT hardware.
- Preserve the existing encoder interface.
- Verify quadrature decoding and direction.
- Handle counter overflow.
- Review multicore synchronization.

### Navigation and TinyML

- Implement wheel odometry.
- Develop classical maze-navigation algorithms.
- Integrate TinyML-based estimation.
- Evaluate robustness against sensor noise and hardware uncertainties.
- Compare simulation and real-world performance.

The detailed development backlog is maintained in [TODO.md](TODO.md).

## Validation Status

The FreeRTOS refactor has been successfully compiled and linked using PlatformIO.

**Hardware validation remains pending.**

The current firmware should therefore be considered an implemented RTOS architecture awaiting runtime verification, not a fully tested autonomous navigation system.
