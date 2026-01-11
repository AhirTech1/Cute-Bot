// ============================================================================
// CuteBot - Leg Controller Implementation
// ============================================================================

#include "LegController.h"
#include "Config.h"

// ============================================================================
// Constructor
// ============================================================================
LegController::LegController()
    : _currentFL(SERVO_CENTER), _currentFR(SERVO_CENTER),
      _currentBL(SERVO_CENTER), _currentBR(SERVO_CENTER) {}

// ============================================================================
// Initialize Servos
// ============================================================================
void LegController::begin() {
  // Allow allocation of all timers for servos
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  // Attach servos to pins
  _servoFL.setPeriodHertz(50);
  _servoFR.setPeriodHertz(50);
  _servoBL.setPeriodHertz(50);
  _servoBR.setPeriodHertz(50);

  _servoFL.attach(SERVO_FL_PIN, 500, 2400);
  _servoFR.attach(SERVO_FR_PIN, 500, 2400);
  _servoBL.attach(SERVO_BL_PIN, 500, 2400);
  _servoBR.attach(SERVO_BR_PIN, 500, 2400);

  // Start at standing position
  stand();
}

// ============================================================================
// Set Angles Directly (uses calibration)
// ============================================================================
void LegController::setAngles(int fl, int fr, int bl, int br) {
  // Use setServoAngle which applies calibration
  setServoAngle(0, fl);
  setServoAngle(1, fr);
  setServoAngle(2, bl);
  setServoAngle(3, br);
}

// ============================================================================
// Set Individual Servo Angle (0=FL, 1=FR, 2=BL, 3=BR)
// Applies calibration offsets and inversions
// ============================================================================
void LegController::setServoAngle(int index, int angle) {
  angle = constrain(angle, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
  int calibratedAngle = angle;

  switch (index) {
  case 0: // Front Left
    if (SERVO_FL_INVERT)
      calibratedAngle = 180 - angle;
    calibratedAngle += SERVO_FL_OFFSET;
    calibratedAngle = constrain(calibratedAngle, 0, 180);
    _servoFL.write(calibratedAngle);
    _currentFL = angle;
    break;
  case 1: // Front Right
    if (SERVO_FR_INVERT)
      calibratedAngle = 180 - angle;
    calibratedAngle += SERVO_FR_OFFSET;
    calibratedAngle = constrain(calibratedAngle, 0, 180);
    _servoFR.write(calibratedAngle);
    _currentFR = angle;
    break;
  case 2: // Back Left
    if (SERVO_BL_INVERT)
      calibratedAngle = 180 - angle;
    calibratedAngle += SERVO_BL_OFFSET;
    calibratedAngle = constrain(calibratedAngle, 0, 180);
    _servoBL.write(calibratedAngle);
    _currentBL = angle;
    break;
  case 3: // Back Right
    if (SERVO_BR_INVERT)
      calibratedAngle = 180 - angle;
    calibratedAngle += SERVO_BR_OFFSET;
    calibratedAngle = constrain(calibratedAngle, 0, 180);
    _servoBR.write(calibratedAngle);
    _currentBR = angle;
    break;
  }
}

// ============================================================================
// Move To (with speed control)
// ============================================================================
void LegController::moveTo(int fl, int fr, int bl, int br, int speedMs) {
  smoothMove(fl, fr, bl, br, speedMs);
}

// ============================================================================
// Smooth Move Helper (with calibration applied)
// ============================================================================
void LegController::smoothMove(int targetFL, int targetFR, int targetBL,
                               int targetBR, int stepDelay) {
  targetFL = constrain(targetFL, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
  targetFR = constrain(targetFR, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
  targetBL = constrain(targetBL, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);
  targetBR = constrain(targetBR, SERVO_MIN_ANGLE, SERVO_MAX_ANGLE);

  // Find max steps needed
  int steps = max(max(abs(targetFL - _currentFL), abs(targetFR - _currentFR)),
                  max(abs(targetBL - _currentBL), abs(targetBR - _currentBR)));

  if (steps == 0)
    return;

  for (int i = 1; i <= steps; i++) {
    int fl = _currentFL + (targetFL - _currentFL) * i / steps;
    int fr = _currentFR + (targetFR - _currentFR) * i / steps;
    int bl = _currentBL + (targetBL - _currentBL) * i / steps;
    int br = _currentBR + (targetBR - _currentBR) * i / steps;

    // Use setServoAngle to apply calibration!
    setServoAngle(0, fl);
    setServoAngle(1, fr);
    setServoAngle(2, bl);
    setServoAngle(3, br);

    delay(stepDelay);
  }
}

// ============================================================================
// Movement: Stand
// ============================================================================
void LegController::stand() {
  moveTo(SERVO_CENTER, SERVO_CENTER, SERVO_CENTER, SERVO_CENTER);
}

// ============================================================================
// Movement: Sit (cute! front straight, back tucked under)
// ============================================================================
void LegController::sit() {
  // Front legs stay at 90 (straight), back legs fold inward
  moveTo(SERVO_CENTER, SERVO_CENTER, SERVO_CENTER + 50, SERVO_CENTER + 50);
}

// ============================================================================
// Movement: Wiggle (happy!)
// ============================================================================
void LegController::wiggle() {
  for (int i = 0; i < 3; i++) {
    moveTo(SERVO_CENTER - 20, SERVO_CENTER + 20, SERVO_CENTER + 20,
           SERVO_CENTER - 20, 10);
    moveTo(SERVO_CENTER + 20, SERVO_CENTER - 20, SERVO_CENTER - 20,
           SERVO_CENTER + 20, 10);
  }
  stand();
}

// ============================================================================
// Movement: Shake
// ============================================================================
void LegController::shake() {
  for (int i = 0; i < 5; i++) {
    moveTo(SERVO_CENTER - 10, SERVO_CENTER - 10, SERVO_CENTER + 10,
           SERVO_CENTER + 10, 5);
    moveTo(SERVO_CENTER + 10, SERVO_CENTER + 10, SERVO_CENTER - 10,
           SERVO_CENTER - 10, 5);
  }
  stand();
}

// ============================================================================
// Movement: Wave (wave front right leg)
// ============================================================================
void LegController::wave() {
  // Lift one leg and wave
  moveTo(SERVO_CENTER, SERVO_CENTER + 60, SERVO_CENTER, SERVO_CENTER, 20);
  delay(200);
  for (int i = 0; i < 3; i++) {
    moveTo(SERVO_CENTER, SERVO_CENTER + 30, SERVO_CENTER, SERVO_CENTER, 10);
    moveTo(SERVO_CENTER, SERVO_CENTER + 60, SERVO_CENTER, SERVO_CENTER, 10);
  }
  stand();
}

// ============================================================================
// Movement: Stretch
// ============================================================================
void LegController::stretch() {
  moveTo(SERVO_CENTER - 40, SERVO_CENTER + 40, SERVO_CENTER + 40,
         SERVO_CENTER - 40);
  delay(500);
  stand();
}

// ============================================================================
// Movement: Tilt Left
// ============================================================================
void LegController::tiltLeft() {
  moveTo(SERVO_CENTER - 30, SERVO_CENTER - 30, SERVO_CENTER + 30,
         SERVO_CENTER + 30);
}

// ============================================================================
// Movement: Tilt Right
// ============================================================================
void LegController::tiltRight() {
  moveTo(SERVO_CENTER + 30, SERVO_CENTER + 30, SERVO_CENTER - 30,
         SERVO_CENTER - 30);
}

// ============================================================================
// Movement: Bow
// ============================================================================
void LegController::bow() {
  moveTo(SERVO_CENTER + 40, SERVO_CENTER - 40, SERVO_CENTER, SERVO_CENTER);
  delay(500);
  stand();
}

// ============================================================================
// Movement: Look Up
// ============================================================================
void LegController::lookUp() {
  moveTo(SERVO_CENTER - 30, SERVO_CENTER + 30, SERVO_CENTER + 30,
         SERVO_CENTER - 30);
}

// ============================================================================
// Movement: Dance
// ============================================================================
void LegController::dance() {
  // Fun dance routine!
  wiggle();
  delay(100);
  tiltLeft();
  delay(300);
  tiltRight();
  delay(300);
  shake();
  wave();
  stand();
}

// ============================================================================
// Walk Forward
// ============================================================================
void LegController::walkForward(int steps) {
  for (int s = 0; s < steps; s++) {
    // Simple alternating gait
    moveTo(SERVO_CENTER + 30, SERVO_CENTER, SERVO_CENTER, SERVO_CENTER - 30,
           10);
    moveTo(SERVO_CENTER, SERVO_CENTER + 30, SERVO_CENTER - 30, SERVO_CENTER,
           10);
  }
  stand();
}

// ============================================================================
// Walk Backward
// ============================================================================
void LegController::walkBackward(int steps) {
  for (int s = 0; s < steps; s++) {
    moveTo(SERVO_CENTER, SERVO_CENTER - 30, SERVO_CENTER + 30, SERVO_CENTER,
           10);
    moveTo(SERVO_CENTER - 30, SERVO_CENTER, SERVO_CENTER, SERVO_CENTER + 30,
           10);
  }
  stand();
}

// ============================================================================
// Execute Movement
// ============================================================================
void LegController::doMovement(Movement move) {
  switch (move) {
  case Movement::STAND:
    stand();
    break;
  case Movement::SIT:
    sit();
    break;
  case Movement::WALK_FORWARD:
    walkForward();
    break;
  case Movement::WALK_BACKWARD:
    walkBackward();
    break;
  case Movement::WIGGLE:
    wiggle();
    break;
  case Movement::SHAKE:
    shake();
    break;
  case Movement::WAVE:
    wave();
    break;
  case Movement::STRETCH:
    stretch();
    break;
  case Movement::TILT_LEFT:
    tiltLeft();
    break;
  case Movement::TILT_RIGHT:
    tiltRight();
    break;
  case Movement::BOW:
    bow();
    break;
  case Movement::LOOK_UP:
    lookUp();
    break;
  case Movement::DANCE:
    dance();
    break;
  }
}

// ============================================================================
// Update (for future non-blocking animations)
// ============================================================================
void LegController::update() {
  // Reserved for non-blocking animations
}
