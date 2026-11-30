LINE FOLLOWING ROBOT

A line following robot is an autonomous mobile robot that detects and follows a predefined path using infrared (IR) sensors. It is built around an Arduino UNO, which reads the sensors and decides how to steer. The UNO drives two DC gear motors through an L298N motor driver. Based on the sensor readings, the robot continuously adjusts its direction to follow a black line on a white surface.

->Working principle

Five TCRT5000 IR sensors are mounted in a row under the front of the robot. Each sensor shines infrared light on the floor and measures how much comes back.
A white surface reflects most of the light, while a black line absorbs it. Each sensor module compares this against a threshold and outputs a digital HIGH or LOW signal.
The Arduino reads all five outputs and works out where the line is relative to the centre of the robot, from far left to far right.
It then steers proportionally. If the line drifts to one side, the motor on the opposite side speeds up and the near-side motor slows down, bringing the robot back to the centre.
If the line is lost, the robot turns toward the side where it last saw the line. It uses PWM to vary motor speed and make turns smooth.

->Components

Arduino UNO R3,
L298N motor driver (mini),
5 × TCRT5000 IR sensor modules,
2 × TT gear motors with wheels,
9 V battery,
Chassis and jumper wires

->Connections for your robot
Let's use Arduino UNO and L298N as our assumed configuration.
A. Five-channel IR sensor to Arduino
Your long blue sensor board appears to be a five-channel sensor array.
Sensor pin	Arduino UNO
S1 (Left)  	D0
S2	        D1
S3 (Centre)	D2
S4	        D3
S5 (Right)	D4
VCC	        5V
GND	        GND

Check the actual sensor board labels before connecting.
B. L298N to Arduino
L298N	Arduino UNO

IN1  D7
IN2	 D8
IN3	 D9
IN4  D10
GND	 GND

Remove ENA and ENB jumpers if your module has them and you want PWM speed control.
C. L298N to motors
L298N  	Connection
OUT1  	Left motor terminal 1
OUT2	 Left motor terminal 2
OUT3	 Right motor terminal 1
OUT4	 Right motor terminal 2

D. Battery connections
Battery  	  Connection
Positive	   L298N motor supply (+)
Negative	   L298N GND
Arduino GND 	L298N GND

->Applications

Automated guided vehicles in factories and warehouses
Material transport in hospitals
Educational robotics and competitions

Limitations

It can only follow a clearly marked contrast line.
Strong ambient infrared light can disturb the sensors.
The 9 V battery limits runtime and motor power.
