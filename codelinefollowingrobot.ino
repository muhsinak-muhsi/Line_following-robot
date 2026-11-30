#define S1 4   // far left
#define S2 3
#define S3 2   // centre
#define S4 1
#define S5 0   // far right

#define IN1 7
#define IN2 8
#define IN3 9
#define IN4 10

// Your robot was moving BACKWARD, so both are true.
// If one wheel still goes the wrong way, set only that one to false.
#define LEFT_REVERSE  true
#define RIGHT_REVERSE true

// If the robot turns AWAY from the line, change 1 to -1
#define STEER_DIR 1

// Auto-detect which level means "line" at power-on
#define AUTO_CALIBRATE true
#define LINE_LEVEL_DEFAULT HIGH   // used if auto-detect can't decide

// true = just drive both wheels forward (to check direction, wheels lifted)
#define MOTOR_TEST false

// ---- Tuning ----
#define BASE_SPEED  140     // 0-255
#define KP          45      // steering strength
#define KD          15      // damping (reduces wobble)
#define MIN_PWM     80      // below this TT motors only buzz
#define PIVOT_SPEED 140     // when the line is lost (sharp curves)
#define PWM_PERIOD  2000UL  // software PWM period (microseconds)

int lineLevel = LINE_LEVEL_DEFAULT;
int leftCmd = 0, rightCmd = 0;     // -255 .. 255 (positive = robot forward)
float lastPos = 0, prevPos = 0;    // -2 .. +2
unsigned long lastCtl = 0;

void setup() {
  pinMode(S1, INPUT); pinMode(S2, INPUT); pinMode(S3, INPUT);
  pinMode(S4, INPUT); pinMode(S5, INPUT);
  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  setMotors(0, 0);
  updateMotors();

  if (AUTO_CALIBRATE && !MOTOR_TEST) {
    delay(1500);                       // time to place the robot on the line
    int c = digitalRead(S3);
    int l = digitalRead(S1);
    int r = digitalRead(S5);
    if (l == r && c != l) lineLevel = c;   // centre differs from outer sensors
    else lineLevel = LINE_LEVEL_DEFAULT;
  }
}

void setMotors(int left, int right) {
  leftCmd  = constrain(left,  -255, 255);
  rightCmd = constrain(right, -255, 255);
}

// Software PWM (D7/D8 have no hardware PWM)
void driveMotor(int fwdPin, int backPin, int cmd, bool reverse, unsigned long phase) {
  if (reverse) cmd = -cmd;
  int mag = abs(cmd);
  if (mag > 0 && mag < MIN_PWM) mag = MIN_PWM;

  bool on = phase < (unsigned long)mag * PWM_PERIOD / 255;
  int pinOn  = (cmd >= 0) ? fwdPin : backPin;
  int pinOff = (cmd >= 0) ? backPin : fwdPin;

  digitalWrite(pinOff, LOW);
  digitalWrite(pinOn, (mag > 0 && on) ? HIGH : LOW);
}

void updateMotors() {
  unsigned long phase = micros() % PWM_PERIOD;
  driveMotor(IN1, IN2, leftCmd,  LEFT_REVERSE,  phase);   // Wheel 1
  driveMotor(IN4, IN3, rightCmd, RIGHT_REVERSE, phase);   // Wheel 2 (OUT3/OUT4 swapped)
}

void loop() {
  if (MOTOR_TEST) {
    setMotors(BASE_SPEED, BASE_SPEED);
    updateMotors();
    return;
  }

  if (millis() - lastCtl >= 5) {            // control update every 5 ms
    lastCtl = millis();

    bool s[5];
    s[0] = digitalRead(S1) == lineLevel;
    s[1] = digitalRead(S2) == lineLevel;
    s[2] = digitalRead(S3) == lineLevel;
    s[3] = digitalRead(S4) == lineLevel;
    s[4] = digitalRead(S5) == lineLevel;

    const int weight[5] = {-2, -1, 0, 1, 2};
    int count = 0, sum = 0;
    for (int i = 0; i < 5; i++) {
      if (s[i]) { count++; sum += weight[i]; }
    }

    if (count == 5) {                       // all black (junction): go straight
      setMotors(BASE_SPEED, BASE_SPEED);
    }
    else if (count == 0) {                  // line lost: pivot toward last side
      if (lastPos < 0)      setMotors(-PIVOT_SPEED * STEER_DIR,  PIVOT_SPEED * STEER_DIR);
      else if (lastPos > 0) setMotors( PIVOT_SPEED * STEER_DIR, -PIVOT_SPEED * STEER_DIR);
      else                  setMotors(0, 0);
    }
    else {
      float pos = (float)sum / count;       // -2 far left .. +2 far right
      float correction = (KP * pos + KD * (pos - prevPos)) * STEER_DIR;
      prevPos = pos;
      lastPos = pos;
      setMotors(BASE_SPEED + correction, BASE_SPEED - correction);
    }
  }

  updateMotors();                           // must run every loop (software PWM)
}