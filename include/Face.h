// ============================================================================
// CuteBot - Procedural Face System
// ============================================================================
// Draws face elements (eyes, mouth) as shapes that can morph between states
// Smooth interpolation for natural animations
// ============================================================================

#ifndef FACE_H
#define FACE_H

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Arduino.h>

// ============================================================================
// Eye State - defines how one eye looks
// ============================================================================
struct EyeState {
  int16_t x;         // Center X position
  int16_t y;         // Center Y position
  int16_t width;     // Eye width
  int16_t height;    // Eye height (0 = closed/blink)
  int16_t pupilX;    // Pupil offset X (-1 to 1 range scaled)
  int16_t pupilY;    // Pupil offset Y
  uint8_t roundness; // Corner radius (0 = rectangular, higher = rounder)
};

// ============================================================================
// Mouth State - defines how the mouth looks
// ============================================================================
struct MouthState {
  int16_t x;      // Center X
  int16_t y;      // Center Y
  int16_t width;  // Mouth width
  int16_t height; // Mouth height (can be negative for frown)
  int16_t curve;  // Curve amount (positive = smile, negative = frown, 0 = flat)
  bool open;      // Is mouth open (filled) or just outline
};

// ============================================================================
// Full Face State
// ============================================================================
struct FaceState {
  EyeState leftEye;
  EyeState rightEye;
  MouthState mouth;
};

// ============================================================================
// Expression Presets
// ============================================================================
enum class Mood {
  NORMAL,
  HAPPY,
  SAD,
  ANGRY,
  EXCITED,
  SURPRISED,
  SLEEPY,
  WINK_LEFT,
  WINK_RIGHT,
  LOOK_LEFT,
  LOOK_RIGHT,
  LOOK_UP,
  LOOK_DOWN,
  BLINK
};

// ============================================================================
// Face Class - Manages procedural face with animations
// ============================================================================
class Face {
public:
  Face(Adafruit_SSD1306 &display);

  void begin();

  // Set mood with smooth animation
  void setMood(Mood mood);

  // Set mood instantly
  void setMoodInstant(Mood mood);

  // Get current mood
  Mood getMood() const;

  // Update - call in loop() for animations
  void update();

  // Trigger a blink
  void blink();

  // Trigger a wink (quick close-open of one eye)
  void winkLeft();
  void winkRight();

  // Idle behavior
  void setIdleBehavior(bool enabled);
  void setBlinkInterval(uint16_t minMs, uint16_t maxMs);

  // Animation settings
  void setAnimationSpeed(uint8_t speed); // 1-10, higher = faster

  bool isAnimating() const;

private:
  Adafruit_SSD1306 &_display;

  FaceState _currentState;
  FaceState _targetState;
  Mood _currentMood;
  Mood _targetMood;

  // Animation
  bool _isAnimating;
  float _animProgress; // 0.0 to 1.0
  float _animSpeed;    // Progress per update
  unsigned long _lastUpdateTime;

  // Blink state
  bool _isBlinking;
  uint8_t _blinkPhase;
  Mood _moodBeforeBlink;

  // Idle behavior
  bool _idleBehaviorEnabled;
  unsigned long _lastBlinkTime;
  unsigned long _nextBlinkInterval;
  uint16_t _blinkMinMs;
  uint16_t _blinkMaxMs;

  // Get preset face state for a mood
  FaceState getMoodState(Mood mood) const;

  // Interpolate between two states
  FaceState interpolate(const FaceState &from, const FaceState &to,
                        float t) const;
  int16_t lerp(int16_t a, int16_t b, float t) const;

  // Draw the face
  void drawFace(const FaceState &state);
  void drawEye(const EyeState &eye);
  void drawMouth(const MouthState &mouth);

  uint16_t randomInterval();
};

#endif // FACE_H
