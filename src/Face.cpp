// ============================================================================
// CuteBot - Procedural Face Implementation
// ============================================================================
// Cute IrisOLED-inspired face with smooth morphing animations
// ============================================================================

#include "Face.h"

// ============================================================================
// Constructor
// ============================================================================
Face::Face(Adafruit_SSD1306 &display)
    : _display(display), _currentMood(Mood::NORMAL), _targetMood(Mood::NORMAL),
      _isAnimating(false), _animProgress(0.0f), _animSpeed(0.12f),
      _lastUpdateTime(0), _isBlinking(false), _blinkPhase(0),
      _moodBeforeBlink(Mood::NORMAL), _idleBehaviorEnabled(true),
      _lastBlinkTime(0), _nextBlinkInterval(3000), _blinkMinMs(2500),
      _blinkMaxMs(5000) {
  _currentState = getMoodState(Mood::NORMAL);
  _targetState = _currentState;
}

// ============================================================================
// Initialize
// ============================================================================
void Face::begin() {
  randomSeed(analogRead(0));
  _lastBlinkTime = millis();
  _nextBlinkInterval = randomInterval();
  setMoodInstant(Mood::NORMAL);
}

// ============================================================================
// Get Mood State Preset - IrisOLED inspired cute expressions
// ============================================================================
FaceState Face::getMoodState(Mood mood) const {
  FaceState state;

  // Eye positions - centered with good spacing (like IrisOLED)
  const int16_t LEFT_EYE_X = 38;
  const int16_t RIGHT_EYE_X = 90;
  const int16_t EYE_Y = 26;
  const int16_t MOUTH_Y = 54;

  // Default cute eyes - tall rounded rectangles like IrisOLED
  EyeState defaultEye = {0, EYE_Y, 22, 28, 0, 0, 8};
  MouthState defaultMouth = {64, MOUTH_Y, 12, 4, 4, false};

  switch (mood) {
  case Mood::NORMAL:
    state.leftEye = {LEFT_EYE_X, EYE_Y, 30, 38, 0, 0, 12};
    state.rightEye = {RIGHT_EYE_X, EYE_Y, 30, 38, 0, 0, 12};
    state.mouth = {64, MOUTH_Y, 12, 3, 2, false};
    break;

  case Mood::HAPPY:
    state.leftEye = {LEFT_EYE_X, EYE_Y + 4, 32, 18, 0, 0, 9};
    state.rightEye = {RIGHT_EYE_X, EYE_Y + 4, 32, 18, 0, 0, 9};
    state.mouth = {64, MOUTH_Y, 16, 4, 3, false};
    break;

  case Mood::SAD:
    state.leftEye = {LEFT_EYE_X, EYE_Y + 6, 28, 32, 0, 5, 10};
    state.rightEye = {RIGHT_EYE_X, EYE_Y + 6, 28, 32, 0, 5, 10};
    state.mouth = {64, MOUTH_Y + 2, 10, 3, -2, false};
    break;

  case Mood::ANGRY:
    state.leftEye = {LEFT_EYE_X, EYE_Y + 2, 32, 20, 0, 0, 5};
    state.rightEye = {RIGHT_EYE_X, EYE_Y + 2, 32, 20, 0, 0, 5};
    state.mouth = {64, MOUTH_Y, 14, 3, -1, false};
    break;

  case Mood::EXCITED:
    state.leftEye = {LEFT_EYE_X, EYE_Y - 2, 34, 42, 0, 0, 14};
    state.rightEye = {RIGHT_EYE_X, EYE_Y - 2, 34, 42, 0, 0, 14};
    state.mouth = {64, MOUTH_Y, 14, 6, 3, true};
    break;

  case Mood::SURPRISED:
    state.leftEye = {LEFT_EYE_X, EYE_Y - 4, 36, 44, 0, 0, 18};
    state.rightEye = {RIGHT_EYE_X, EYE_Y - 4, 36, 44, 0, 0, 18};
    state.mouth = {64, MOUTH_Y + 2, 10, 10, 0, true};
    break;

  case Mood::SLEEPY:
    state.leftEye = {LEFT_EYE_X, EYE_Y + 4, 30, 12, 0, 0, 6};
    state.rightEye = {RIGHT_EYE_X, EYE_Y + 4, 30, 12, 0, 0, 6};
    state.mouth = {64, MOUTH_Y, 8, 3, 1, false};
    break;

  case Mood::WINK_LEFT:
    state.leftEye = {LEFT_EYE_X, EYE_Y + 2, 30, 4, 0, 0, 2};
    state.rightEye = {RIGHT_EYE_X, EYE_Y, 30, 38, 0, 0, 12};
    state.mouth = {64, MOUTH_Y, 14, 4, 2, false};
    break;

  case Mood::WINK_RIGHT:
    state.leftEye = {LEFT_EYE_X, EYE_Y, 30, 38, 0, 0, 12};
    state.rightEye = {RIGHT_EYE_X, EYE_Y + 2, 30, 4, 0, 0, 2};
    state.mouth = {64, MOUTH_Y, 14, 4, 2, false};
    break;

  case Mood::LOOK_LEFT:
    state.leftEye = {LEFT_EYE_X, EYE_Y, 30, 38, -7, 0, 12};
    state.rightEye = {RIGHT_EYE_X, EYE_Y, 30, 38, -7, 0, 12};
    state.mouth = {64, MOUTH_Y, 12, 3, 2, false};
    break;

  case Mood::LOOK_RIGHT:
    state.leftEye = {LEFT_EYE_X, EYE_Y, 30, 38, 7, 0, 12};
    state.rightEye = {RIGHT_EYE_X, EYE_Y, 30, 38, 7, 0, 12};
    state.mouth = {64, MOUTH_Y, 12, 3, 2, false};
    break;

  case Mood::LOOK_UP:
    state.leftEye = {LEFT_EYE_X, EYE_Y, 30, 38, 0, -8, 12};
    state.rightEye = {RIGHT_EYE_X, EYE_Y, 30, 38, 0, -8, 12};
    state.mouth = {64, MOUTH_Y, 12, 3, 2, false};
    break;

  case Mood::LOOK_DOWN:
    state.leftEye = {LEFT_EYE_X, EYE_Y, 30, 38, 0, 8, 12};
    state.rightEye = {RIGHT_EYE_X, EYE_Y, 30, 38, 0, 8, 12};
    state.mouth = {64, MOUTH_Y, 12, 3, 2, false};
    break;

  case Mood::BLINK:
    state.leftEye = {LEFT_EYE_X, EYE_Y, 30, 4, 0, 0, 2};
    state.rightEye = {RIGHT_EYE_X, EYE_Y, 30, 4, 0, 0, 2};
    state.mouth = {64, MOUTH_Y, 12, 3, 2, false};
    break;

  default:
    return getMoodState(Mood::NORMAL);
  }

  return state;
}

// ============================================================================
// Set Mood with Animation
// ============================================================================
void Face::setMood(Mood mood) {
  if (mood == _currentMood && !_isAnimating && !_isBlinking) {
    return;
  }

  _targetMood = mood;
  _targetState = getMoodState(mood);
  _isAnimating = true;
  _animProgress = 0.0f;
}

// ============================================================================
// Set Mood Instantly
// ============================================================================
void Face::setMoodInstant(Mood mood) {
  _currentMood = mood;
  _targetMood = mood;
  _currentState = getMoodState(mood);
  _targetState = _currentState;
  _isAnimating = false;
  drawFace(_currentState);
}

// ============================================================================
// Get Mood
// ============================================================================
Mood Face::getMood() const { return _currentMood; }

// ============================================================================
// Update - call every loop
// ============================================================================
void Face::update() {
  unsigned long currentTime = millis();

  if (_isAnimating) {
    _animProgress += _animSpeed;

    if (_animProgress >= 1.0f) {
      _animProgress = 1.0f;
      _currentState = _targetState;
      _currentMood = _targetMood;
      _isAnimating = false;

      if (_isBlinking) {
        _blinkPhase++;
        if (_blinkPhase == 1) {
          // Finished closing, now open back up
          setMood(_moodBeforeBlink);
        } else {
          // Finished opening, blink complete
          _isBlinking = false;
          _blinkPhase = 0;
        }
      }
    } else {
      FaceState interpolated =
          interpolate(_currentState, _targetState, _animProgress);
      drawFace(interpolated);
    }

    if (!_isAnimating) {
      drawFace(_currentState);
    }
    return;
  }

  if (_idleBehaviorEnabled && !_isBlinking) {
    if (currentTime - _lastBlinkTime >= _nextBlinkInterval) {
      blink();
      _lastBlinkTime = currentTime;
      _nextBlinkInterval = randomInterval();
    }
  }
}

// ============================================================================
// Blink
// ============================================================================
void Face::blink() {
  if (!_isBlinking && !_isAnimating) {
    _isBlinking = true;
    _blinkPhase = 0;
    _moodBeforeBlink = _currentMood;

    // Get blink state but KEEP current mouth
    FaceState blinkState = getMoodState(Mood::BLINK);
    blinkState.mouth = _currentState.mouth; // Preserve mouth!

    _targetMood = Mood::BLINK;
    _targetState = blinkState;
    _isAnimating = true;
    _animProgress = 0.0f;
  }
}

// ============================================================================
// Wink Left (quick close-open of left eye)
// ============================================================================
void Face::winkLeft() {
  if (!_isBlinking && !_isAnimating) {
    _isBlinking = true;
    _blinkPhase = 0;
    _moodBeforeBlink = _currentMood;

    // Create wink state - left eye closed, right eye normal
    FaceState winkState = _currentState;
    winkState.leftEye.height = 4; // Closed
    winkState.leftEye.roundness = 2;
    // Right eye stays as-is
    winkState.mouth = _currentState.mouth; // Preserve mouth!

    _targetMood = Mood::WINK_LEFT;
    _targetState = winkState;
    _isAnimating = true;
    _animProgress = 0.0f;
  }
}

// ============================================================================
// Wink Right (quick close-open of right eye)
// ============================================================================
void Face::winkRight() {
  if (!_isBlinking && !_isAnimating) {
    _isBlinking = true;
    _blinkPhase = 0;
    _moodBeforeBlink = _currentMood;

    // Create wink state - right eye closed, left eye normal
    FaceState winkState = _currentState;
    winkState.rightEye.height = 4; // Closed
    winkState.rightEye.roundness = 2;
    // Left eye stays as-is
    winkState.mouth = _currentState.mouth; // Preserve mouth!

    _targetMood = Mood::WINK_RIGHT;
    _targetState = winkState;
    _isAnimating = true;
    _animProgress = 0.0f;
  }
}

// ============================================================================
// Interpolate Between States
// ============================================================================
FaceState Face::interpolate(const FaceState &from, const FaceState &to,
                            float t) const {
  // Smooth easing
  float eased = t * t * (3.0f - 2.0f * t);

  FaceState result;

  result.leftEye.x = lerp(from.leftEye.x, to.leftEye.x, eased);
  result.leftEye.y = lerp(from.leftEye.y, to.leftEye.y, eased);
  result.leftEye.width = lerp(from.leftEye.width, to.leftEye.width, eased);
  result.leftEye.height = lerp(from.leftEye.height, to.leftEye.height, eased);
  result.leftEye.pupilX = lerp(from.leftEye.pupilX, to.leftEye.pupilX, eased);
  result.leftEye.pupilY = lerp(from.leftEye.pupilY, to.leftEye.pupilY, eased);
  result.leftEye.roundness =
      lerp(from.leftEye.roundness, to.leftEye.roundness, eased);

  result.rightEye.x = lerp(from.rightEye.x, to.rightEye.x, eased);
  result.rightEye.y = lerp(from.rightEye.y, to.rightEye.y, eased);
  result.rightEye.width = lerp(from.rightEye.width, to.rightEye.width, eased);
  result.rightEye.height =
      lerp(from.rightEye.height, to.rightEye.height, eased);
  result.rightEye.pupilX =
      lerp(from.rightEye.pupilX, to.rightEye.pupilX, eased);
  result.rightEye.pupilY =
      lerp(from.rightEye.pupilY, to.rightEye.pupilY, eased);
  result.rightEye.roundness =
      lerp(from.rightEye.roundness, to.rightEye.roundness, eased);

  result.mouth.x = lerp(from.mouth.x, to.mouth.x, eased);
  result.mouth.y = lerp(from.mouth.y, to.mouth.y, eased);
  result.mouth.width = lerp(from.mouth.width, to.mouth.width, eased);
  result.mouth.height = lerp(from.mouth.height, to.mouth.height, eased);
  result.mouth.curve = lerp(from.mouth.curve, to.mouth.curve, eased);
  result.mouth.open = (t > 0.5f) ? to.mouth.open : from.mouth.open;

  return result;
}

int16_t Face::lerp(int16_t a, int16_t b, float t) const {
  return a + (int16_t)((b - a) * t);
}

// ============================================================================
// Draw Face
// ============================================================================
void Face::drawFace(const FaceState &state) {
  _display.clearDisplay();
  drawEye(state.leftEye);
  drawEye(state.rightEye);
  drawMouth(state.mouth);
  _display.display();
}

// ============================================================================
// Draw Eye - IrisOLED style (white rounded rect, black pupil, highlight)
// ============================================================================
void Face::drawEye(const EyeState &eye) {
  if (eye.height <= 4) {
    // Closed eye - horizontal line
    _display.fillRoundRect(eye.x - eye.width / 2, eye.y - 2, eye.width, 4, 2,
                           WHITE);
    return;
  }

  int16_t eyeLeft = eye.x - eye.width / 2;
  int16_t eyeTop = eye.y - eye.height / 2;

  // Draw white eye shape
  _display.fillRoundRect(eyeLeft, eyeTop, eye.width, eye.height, eye.roundness,
                         WHITE);

  // Calculate pupil size and position
  int16_t pupilW = eye.width / 2;
  int16_t pupilH = min(eye.height / 2, pupilW + 4);
  int16_t pupilX = eye.x + eye.pupilX;
  int16_t pupilY = eye.y + eye.pupilY;

  // Constrain pupil inside eye
  int16_t maxOffsetX = (eye.width - pupilW) / 2 - 2;
  int16_t maxOffsetY = (eye.height - pupilH) / 2 - 2;
  pupilX = constrain(pupilX, eye.x - maxOffsetX, eye.x + maxOffsetX);
  pupilY = constrain(pupilY, eye.y - maxOffsetY, eye.y + maxOffsetY);

  // Draw black pupil (oval/rounded rect for cuter look)
  int16_t pupilLeft = pupilX - pupilW / 2;
  int16_t pupilTop = pupilY - pupilH / 2;
  _display.fillRoundRect(pupilLeft, pupilTop, pupilW, pupilH, pupilW / 3,
                         BLACK);

  // Draw highlight (small white dot in pupil for that anime sparkle)
  int16_t hlX = pupilX - pupilW / 4;
  int16_t hlY = pupilY - pupilH / 4;
  int16_t hlSize = max(2, min(pupilW, pupilH) / 4);
  _display.fillCircle(hlX, hlY, hlSize, WHITE);
}

// ============================================================================
// Draw Mouth - Small cute curved line
// ============================================================================
void Face::drawMouth(const MouthState &mouth) {
  int16_t left = mouth.x - mouth.width / 2;

  if (mouth.open) {
    // Open mouth - filled ellipse
    int16_t top = mouth.y - mouth.height / 2;
    _display.fillRoundRect(left, top, mouth.width, mouth.height,
                           mouth.height / 2, WHITE);
  } else {
    // Curved line mouth
    // Draw as a series of pixels forming a smooth curve
    for (int16_t i = 0; i <= mouth.width; i++) {
      float t = (float)i / mouth.width - 0.5f; // -0.5 to 0.5
      // Parabola for natural curve
      int16_t curveY = (int16_t)(mouth.curve * 4.0f * t * t);
      int16_t x = left + i;
      int16_t y = mouth.y + mouth.curve - curveY; // Invert for smile

      // Draw 2-3 pixel thick line for visibility
      _display.drawPixel(x, y, WHITE);
      _display.drawPixel(x, y + 1, WHITE);
      if (abs(mouth.curve) > 3) {
        _display.drawPixel(x, y + 2, WHITE);
      }
    }
  }
}

// ============================================================================
// Settings
// ============================================================================
void Face::setIdleBehavior(bool enabled) { _idleBehaviorEnabled = enabled; }

void Face::setBlinkInterval(uint16_t minMs, uint16_t maxMs) {
  _blinkMinMs = minMs;
  _blinkMaxMs = maxMs;
}

void Face::setAnimationSpeed(uint8_t speed) {
  _animSpeed = 0.05f + (speed - 1) * 0.02f;
  _animSpeed = constrain(_animSpeed, 0.05f, 0.25f);
}

bool Face::isAnimating() const { return _isAnimating; }

uint16_t Face::randomInterval() { return random(_blinkMinMs, _blinkMaxMs + 1); }
