/*
 * Automatic solar tracker - Arduino adaptation
 *
 * The original project report describes an analog LDR + L293D circuit with
 * no microcontroller. This sketch is a separate Arduino adaptation of the
 * same two-sensor, single-axis tracking idea; it is not the original
 * implementation.
 *
 * Wiring (Arduino Uno + one L293D channel):
 *   Left LDR divider midpoint  -> A0
 *   Right LDR divider midpoint -> A1
 *   Arduino D5                 -> L293D pin 2 (1A)
 *   Arduino D6                 -> L293D pin 7 (2A)
 *   Arduino D9 (PWM)            -> L293D pin 1 (1,2EN)
 *   DC motor                   -> L293D pins 3 and 6
 *   L293D pin 16 (logic Vcc)    -> Arduino 5V
 *   L293D pin 8 (motor supply)  -> suitable external motor supply
 *   L293D pins 4, 5, 12, 13     -> GND
 *   Arduino GND                 -> motor supply GND (common ground)
 *
 * For each LDR divider, connect 5V -> LDR -> analog input -> 10k resistor
 * -> GND. If readings move in the wrong direction, swap A0/A1 or reverse
 * the motor wires.
 */

const uint8_t LEFT_LDR_PIN = A0;
const uint8_t RIGHT_LDR_PIN = A1;
const uint8_t MOTOR_IN_1_PIN = 5;
const uint8_t MOTOR_IN_2_PIN = 6;
const uint8_t MOTOR_ENABLE_PIN = 9;  // PWM input on L293D pin 1

// Tune these for the sensor spacing and motorized mount.
const int TRACKING_DEADBAND = 35;    // ADC counts (0-1023)
const int MIN_LIGHT_LEVEL = 40;      // Do not move in near-darkness
const uint8_t MOTOR_SPEED = 150;     // PWM duty (0-255)
const unsigned long SAMPLE_INTERVAL_MS = 100;
const unsigned long MOVE_PULSE_MS = 120;
const unsigned long SETTLE_INTERVAL_MS = 350;

unsigned long lastSampleAt = 0;
unsigned long motorStopAt = 0;
unsigned long nextMoveAt = 0;
bool motorRunning = false;

int readAverage(uint8_t pin) {
  const uint8_t sampleCount = 8;
  unsigned long total = 0;
  for (uint8_t i = 0; i < sampleCount; ++i) {
    total += analogRead(pin);
    delay(2);
  }
  return total / sampleCount;
}

void stopMotor() {
  analogWrite(MOTOR_ENABLE_PIN, 0);
  digitalWrite(MOTOR_IN_1_PIN, LOW);
  digitalWrite(MOTOR_IN_2_PIN, LOW);
  motorRunning = false;
}

void moveTowardLeft() {
  digitalWrite(MOTOR_IN_1_PIN, HIGH);
  digitalWrite(MOTOR_IN_2_PIN, LOW);
  analogWrite(MOTOR_ENABLE_PIN, MOTOR_SPEED);
  motorRunning = true;
  motorStopAt = millis() + MOVE_PULSE_MS;
  nextMoveAt = motorStopAt + SETTLE_INTERVAL_MS;
}

void moveTowardRight() {
  digitalWrite(MOTOR_IN_1_PIN, LOW);
  digitalWrite(MOTOR_IN_2_PIN, HIGH);
  analogWrite(MOTOR_ENABLE_PIN, MOTOR_SPEED);
  motorRunning = true;
  motorStopAt = millis() + MOVE_PULSE_MS;
  nextMoveAt = motorStopAt + SETTLE_INTERVAL_MS;
}

void setup() {
  pinMode(MOTOR_IN_1_PIN, OUTPUT);
  pinMode(MOTOR_IN_2_PIN, OUTPUT);
  pinMode(MOTOR_ENABLE_PIN, OUTPUT);
  stopMotor();
  Serial.begin(9600);
}

void loop() {
  const unsigned long now = millis();

  if (motorRunning && (long)(now - motorStopAt) >= 0) {
    stopMotor();
  }
  if (motorRunning || (long)(now - nextMoveAt) < 0) {
    return;
  }
  if (now - lastSampleAt < SAMPLE_INTERVAL_MS) {
    return;
  }
  lastSampleAt = now;

  const int leftLight = readAverage(LEFT_LDR_PIN);
  const int rightLight = readAverage(RIGHT_LDR_PIN);
  const int difference = leftLight - rightLight;

  Serial.print("left=");
  Serial.print(leftLight);
  Serial.print(" right=");
  Serial.print(rightLight);
  Serial.print(" difference=");
  Serial.println(difference);

  if (leftLight < MIN_LIGHT_LEVEL && rightLight < MIN_LIGHT_LEVEL) {
    stopMotor();
  } else if (difference > TRACKING_DEADBAND) {
    moveTowardLeft();
  } else if (difference < -TRACKING_DEADBAND) {
    moveTowardRight();
  } else {
    stopMotor();
  }
}
