
# Technical TODOs

## Sensor acquisition

- [ ] **Five-sensor support:** Expand the current two-sensor VL53L0X implementation to the planned five-sensor configuration.
- [ ] **Per-sensor validity and freshness:** Maintain independent validity flags and measurement timestamps for each sensor. The current implementation has individual validity flags but uses a shared timestamp assigned after sequential reads.
- [ ] **Non-blocking acquisition:** Investigate asynchronous or non-blocking sensor reads to avoid exceeding the ToFTask's 100 ms period.
- [ ] **Timeout and failure recovery:** Handle repeated measurement errors, I2C communication failures, and unavailable sensors.
- [ ] **Hardware validation:** Measure sensor read durations and verify the actual ToFTask execution time.

## Navigation and safety

- [ ] Define the maximum acceptable age of each sensor measurement.
- [ ] Implement freshness validation for EncoderSnapshot data.
- [ ] Validate safe motor stopping when sensor data is missing, invalid, or stale. Basic stop-command handling is implemented but not hardware-tested.
- [ ] Verify motor command timeout behavior (currently 300 ms).
- [ ] Improve handling of partial initialization failures, including failed task creation.

## FreeRTOS validation

- [ ] Verify task priorities and scheduling behavior on hardware.
- [ ] Measure actual task periods, execution times, and scheduling jitter.
- [ ] Verify queue communication and data freshness.
- [ ] Check task stack usage and available heap memory.
- [ ] Validate the 25 ms motor control loop and measured `dt` values.

## Encoder handling

- [ ] **Refactor encoder counting to ESP32-S3 PCNT hardware.**
  - Replace GPIO interrupt-based counting.
  - Preserve the existing encoder API.
  - Verify quadrature decoding and rotation direction.
  - Handle hardware counter overflow.
  - Review synchronization and consistency of left/right encoder snapshots.
  - Validate pulse counting on real hardware.