# Power Supply Experiments

## Objective

The purpose of these experiments was to investigate how sudden motor startup affects the battery voltage and whether the resulting voltage drop propagates to the output of the DC-DC buck converter supplying the electronics.

The main questions were:

- How much does the battery voltage drop when both motors start simultaneously?
- Does the buck converter maintain a stable output during these load transients?
- Could these transients pose a risk to the embedded electronics?

## Experimental Setup

Two DC motors were connected to the motor driver and powered from the battery. The battery voltage and the output voltage of the buck converter were monitored during repeated motor startup events.

An **open-loop PWM step** was applied to both motors: the motor command alternated between zero and maximum PWM (255 on an 8-bit scale). The motors were periodically switched on and off, producing repeated load transients.

**Timing note:** The exact ON and OFF durations are not reliably associated with every recorded run. An earlier development note contains an example with 4 seconds at maximum PWM followed by 2 seconds at zero PWM, but this should not be assumed to describe all the plots. The motor's measured speed was not the commanded input in this test; the input was the PWM command.

These measurements were performed during prototype testing, without a documented representative floor-driving load.

## Measured Quantities

- Battery voltage (V)
- Buck converter output voltage (V)

The existing plots use sample index on the horizontal axis. Without a verified sampling period or timestamp for each sample, they should not be interpreted as time-calibrated transient waveforms.

## Results and Observations

The available figures show noticeable battery-voltage drops coinciding with switching transients. In one recorded test, the battery voltage was generally around 7.1 V and briefly dropped to approximately 6.8–6.85 V, corresponding to a drop on the order of 0.25–0.3 V.

In the same test, the measured buck output remained close to 5.15–5.16 V, with much smaller variation than the battery voltage at the recorded sampling resolution. Other plots show a buck output around 5.1 V.

These observations suggest that the buck converter maintained its output under the tested conditions. They **do not prove** the absence of shorter voltage dips between samples or under heavier motor loading.

### Existing Figures

**Battery and buck output during repeated motor startup:**

![Battery voltage and buck converter output](../figures/power-supply/output%20%281%29.png)

**Detailed battery voltage view:**

![Battery voltage detail](../figures/power-supply/output%20%282%29.png)

**Detailed buck converter output view:**

![Buck output voltage detail](../figures/power-supply/output%20%283%29.png)

**Additional battery and buck voltage recording:**

![Additional power supply voltage recording](../figures/power-supply/output.png)

## Configuration Uncertainty

There may have been experiments with both a lower-voltage buck configuration (recalled as approximately 3 V) and a 5 V configuration. However, the available figures clearly identify only outputs around 5.1–5.16 V. The lower-voltage test cannot currently be matched reliably to a specific recording or figure, so no separate numerical conclusion is reported for it.

## Limitations and Next Steps

- Exact switching periods and acquisition timing are not verified for all recordings.
- The plots do not provide sufficiently fine time resolution to rule out brief supply dips.
- The exact converter settings and test conditions were not recorded consistently.
- The test should be repeated under actual robot driving load, including acceleration, turning and near-stall conditions.
- Future tests should record the PWM command, microcontroller timestamps, battery voltage, buck output voltage, and measurement settings in a standard format.
- If verifying brief brownout-relevant transients is the goal, an oscilloscope or a suitably fast acquisition system should be used.

## Conclusion

The early tests indicate that simultaneous motor startup causes measurable battery-voltage sag, while the buck converter output remained comparatively stable in the available recordings. This is an encouraging preliminary observation, not a final validation of the robot's power supply under real driving conditions.
