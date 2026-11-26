# Motor Control Experiments

## Objective

Characterize the response of the robot's DC motor drivetrain and evaluate how well the PI speed controllers track different wheel-speed references. Encoder counts are used to estimate wheel speed in `counts/s`.

## Previous experiments

### Test setup

All motor-control experiments described below were performed **with the robot supported on a stand and its wheels rotating freely above the ground**. The tests therefore included motor and drivetrain inertia and friction, but did not include the traction and additional loads associated with driving the robot on the floor.

The firmware used quadrature encoder feedback to estimate wheel speeds. Motor commands were applied through the DRV8833 driver. Some experiments evaluated the PI speed controller; historical controller settings and timing must not be inferred solely from the current source code.

### 1. Maximum-speed step response

**Purpose:** Observe wheel-speed acceleration and the transient response when the speed reference changes abruptly from rest to the maximum target speed used in the experiment.

**Method:** Apply a step change in the target speed and record the encoder-derived speed response. Relevant response characteristics include rise time, overshoot, settling time, steady-state tracking error, and PWM saturation.

**Historical limitation:** The exact step amplitude, duration, controller gains, and supply conditions were not consistently recorded for every run.

### 2. Different step amplitudes and direction reversals

**Purpose:** Compare the response to different target-speed changes, including transitions between positive and negative wheel speeds.

**Method:** Apply multiple step changes of different magnitudes and signs while recording target speed, measured speed, and motor command. Direction reversals are particularly relevant for evaluating drivetrain asymmetry, dead zones, braking behavior, and PI-controller tracking.

**Historical limitation:** Not all individual runs can currently be matched to a verified reference sequence and controller configuration.

### 3. Sinusoidal reference tracking

**Purpose:** Evaluate how well the motor speed follows a continuously varying reference, including both rotational directions when the reference crosses zero.

**Method:** Apply a sinusoidal wheel-speed reference and compare the encoder-derived measured speed with the target. Relevant observations include tracking error, amplitude attenuation, phase lag, and behavior around zero speed.

**Historical limitation:** The tested amplitudes, frequencies, offsets, and controller parameters must be verified from the original experiment settings before quantitative comparisons are made.

## Existing figures

The repository contains plots from earlier development and controller-tuning experiments in [`docs/figures/motor-control/`](../figures/motor-control/):

- `kp003ki03.png`
- `kp04ki03.png`
- `kp04ki03_noencl.png`
- `quadrature_kp008ki014.png`
- `sin_kp003ki03.png`

The filenames preserve the original context of the plots. They should not be treated as complete experimental metadata: conditions such as exact reference sequences, controller settings, and load state need independent confirmation before drawing quantitative conclusions.

## Interpretation and limitations

These bench tests provided initial information about speed control, motor behavior, and differences between operating conditions. However, the old serial logs did not consistently include a machine-readable measurement description, a complete set of settings, and reliable timestamps. Consequently, the experiments are primarily documented as **preliminary engineering tests**, rather than a fully reproducible performance benchmark.

No sawtooth-reference experiment is claimed as completed in this document.

## Planned experiments

Repeat representative tests using a standardized recording procedure:

1. **Free-spinning baseline:** Controlled speed steps with several amplitudes, positive-to-negative reversals, and sinusoidal references, with repeated runs.
2. **Loaded driving tests:** Repeat selected tests with the robot driving on a defined floor surface. Record the robot mass, surface, battery condition, and test configuration.
3. **Controller comparison:** Compare open-loop PWM experiments and closed-loop PI response where applicable. Do not mix PWM input steps with *target-speed* steps in the same analysis.
4. **Repeatability and asymmetry:** Evaluate left/right motor differences and variation across multiple repetitions.

## Measurement recording standard (planned)

**Every run must identify itself before the first data sample is emitted.** The intended implementation is an ESP32 serial measurement stream with a structured start record, timestamped samples, and an explicit end record. A Python capture utility will store each run in its own folder using two files:

```text
recordings/motor-dynamics/step-response/<run-id>/
├── metadata.json
└── data.csv
```

The exact subfolder reflects the *experiment performed*, not the sensor used to measure it.

### Required metadata

Each `metadata.json` should contain:

| Field | Meaning |
|---|---|
| `experiment_id` | Unique run identifier |
| `experiment_type` | `step_response`, `sinusoidal_response`, etc. |
| `timestamp_utc` | PC-recorded start time in UTC |
| `firmware_revision` | Git commit or firmware build identifier |
| `motor_selection` | Left, right, or both motors |
| `test_setup` | `wheels_off_ground` or `floor_loaded` |
| `control_mode` | `open_loop_pwm` or `closed_loop_pi` |
| `reference_profile` | Step levels and timing, or sinusoid amplitude, frequency and offset |
| `controller_parameters` | PI gains and relevant limits; `null` for open-loop tests |
| `sample_period_ms` | Configured sampling period |
| `encoder_counts_per_rev` | Calibrated resolution and decoding mode, if known |
| `supply_conditions` | Battery/buck voltages if measured, or `null` |
| `notes` | Additional setup details and known issues |

Unknown values must be stored as `null` or explicitly marked `unknown`, **never guessed**.

### Sample data

For a closed-loop, two-motor experiment, the CSV should contain at least:

```csv
elapsed_time_us,left_target_counts_s,left_measured_counts_s,left_pwm,right_target_counts_s,right_measured_counts_s,right_pwm
```

The timestamp must be produced on the ESP32 using a monotonic clock, rather than inferred from serial arrival time. The logger should avoid blocking the control loop; dropped samples and overflow conditions should be detectable.

### Recommended evaluation metrics

- **Step tests:** rise time, settling time, overshoot, steady-state error, and PWM saturation.
- **Direction reversal:** reversal delay, asymmetry between directions, and tracking error.
- **Sinusoidal tests:** RMS tracking error, amplitude ratio, phase lag (where meaningful), and zero-crossing behavior.
- **Repeated tests:** run-to-run variability under the same documented conditions.

This measurement format is a **design proposal, not yet implemented firmware functionality**. New measurements should use it after the serial logger and Python capture tool have been developed and validated.
