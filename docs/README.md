# ESP32-S3 Labyrinth Robot

An ESP32-S3 based mobile labyrinth robot developed as a modular platform for experimenting with motion control, distance sensing, autonomous navigation and later intelligent/TinyML-based navigation methods.

Project Status

The project is currently under active development.

Implemented so far:

Dual DC motor control
Bidirectional PWM motor driving
Quadrature encoder support for both motors
Encoder-based wheel speed measurement
Separate PI speed controllers for the left and right motors
Closed-loop motor speed control test implementation
Two VL53L0X Time-of-Flight distance sensors
Separate I²C buses for the front and right ToF sensors
Continuous distance measurement
Basic sensor timeout detection
Modular software structure