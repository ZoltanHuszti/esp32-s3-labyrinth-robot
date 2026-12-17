# Technical TODOs

## Sensor acquisition

- [ ] **Per-sensor validity and freshness:** Each of the five VL53L0X sensors should have its own validity flag and measurement timestamp. The current implementation uses a shared timestamp assigned after sequential sensor reads.
- [ ] **Non-blocking acquisition:** Investigate asynchronous or non-blocking sensor reads to avoid exceeding the SensorTask's 100 ms period.
- [ ] **Timeout and failure recovery:** Define how the system handles repeated sensor errors, I2C communication failures, and unavailable sensors.
- [ ] **Hardware validation:** Measure sensor read durations and verify the actual task execution times on the ESP32-S3.

## Navigation and safety

- [ ] Define the maximum acceptable age of each sensor measurement.
- [ ] Implement safe motor stopping when required sensor data is missing, invalid, or stale.
- [ ] Verify FreeRTOS task priorities, scheduling behavior, and queue communication on hardware.