// ============================================================================
// CuteBot - Leg Controller
// ============================================================================
// Controls 4 servo motors for quadruped leg movements
// ============================================================================

#ifndef LEG_CONTROLLER_H
#define LEG_CONTROLLER_H

#include <Arduino.h>
#include <ESP32Servo.h>

// ============================================================================
// Movement Types
// ============================================================================
enum class Movement {
  STAND,         // Neutral standing position
  SIT,           // Legs folded down
  WALK_FORWARD,  // Walking gait forward
  WALK_BACKWARD, // Walking gait backward
  WIGGLE,        // Happy wiggle
  SHAKE,         // Shaking/vibrate
  WAVE,          // Wave one leg
  STRETCH,       // Stretch legs out
  TILT_LEFT,     // Lean left
  TILT_RIGHT,    // Lean right
  BOW,           // Bow down (front legs lower)
  LOOK_UP,       // Raise front, lower back
  DANCE          // Dance routine
};

// ============================================================================
// Leg Controller Class
// ============================================================================
class LegController {
public:
  LegController();

  // Initialize servos
  void begin();

  // Set all servos to specific angles
  void setAngles(int fl, int fr, int bl, int br);

  // Set individual servo by index (0=FL, 1=FR, 2=BL, 3=BR)
  void setServoAngle(int index, int angle);

  // Smooth move to angles
  void moveTo(int fl, int fr, int bl, int br, int speedMs = 15);

  // Movement actions
  void stand();
  void sit();
  void wiggle();
  void shake();
  void wave();
  void stretch();
  void tiltLeft();
  void tiltRight();
  void bow();
  void lookUp();
  void dance();

  // Walking (blocking for now)
  void walkForward(int steps = 2);
  void walkBackward(int steps = 2);

  // Execute a movement
  void doMovement(Movement move);

  // Update - for non-blocking animations (future)
  void update();

  // Get current angles
  int getAngleFL() const { return _currentFL; }
  int getAngleFR() const { return _currentFR; }
  int getAngleBL() const { return _currentBL; }
  int getAngleBR() const { return _currentBR; }

private:
  Servo _servoFL; // Front Left
  Servo _servoFR; // Front Right
  Servo _servoBL; // Back Left
  Servo _servoBR; // Back Right

  int _currentFL, _currentFR, _currentBL, _currentBR;

  // Helper for smooth movement
  void smoothMove(int targetFL, int targetFR, int targetBL, int targetBR,
                  int stepDelay);
};

#endif // LEG_CONTROLLER_H
