// ============================================================================
// CuteBot - Pet Behavior Implementation
// ============================================================================

#include "PetBehavior.h"
#include "Config.h"

// ============================================================================
// Constructor
// ============================================================================
PetBehavior::PetBehavior(Face &face, LegController &legs)
    : _face(face), _legs(legs), _happiness(70.0f) // Start fairly happy
      ,
      _boredom(10.0f) // Not bored initially
      ,
      _energy(80.0f) // Good energy
      ,
      _attentionNeed(20.0f) // Low attention need
      ,
      _currentState(PetState::IDLE), _temporaryState(PetState::IDLE),
      _inTemporaryState(false), _temporaryStateEnd(0), _lastUpdate(0),
      _lastAction(0), _lastStateChange(0), _lastRandomEvent(0) {}

// ============================================================================
// Main Update
// ============================================================================
void PetBehavior::update() {
  unsigned long now = millis();

  // First call initialization
  if (_lastUpdate == 0) {
    _lastUpdate = now;
    _lastAction = now;
    _lastRandomEvent = now;
    return;
  }

  // Calculate time delta
  float deltaSeconds = (now - _lastUpdate) / 1000.0f;
  _lastUpdate = now;

  // Update internal needs
  updateNeeds(deltaSeconds);

  // Check if temporary state expired
  if (_inTemporaryState && now >= _temporaryStateEnd) {
    _inTemporaryState = false;
  }

  // Decide current state
  PetState newState = _inTemporaryState ? _temporaryState : decideState();

  // State changed?
  if (newState != _currentState) {
    _currentState = newState;
    _lastStateChange = now;
  }

  // Perform periodic actions based on state
  if (now - _lastAction >= PET_ACTION_INTERVAL) {
    performAction();
    _lastAction = now;
  }

  // Random events (looking around, stretching, etc)
  if (now - _lastRandomEvent >= PET_RANDOM_EVENT_INTERVAL) {
    if (random(100) < PET_RANDOM_EVENT_CHANCE) {
      doRandomEvent();
    }
    _lastRandomEvent = now;
  }
}

// ============================================================================
// Update Internal Needs
// ============================================================================
void PetBehavior::updateNeeds(float deltaSeconds) {
  // Happiness decays slowly
  _happiness -= PET_HAPPINESS_DECAY * deltaSeconds;
  _happiness = constrain(_happiness, 0.0f, 100.0f);

  // Boredom increases without interaction
  _boredom += PET_BOREDOM_RATE * deltaSeconds;
  _boredom = constrain(_boredom, 0.0f, 100.0f);

  // Attention need grows over time
  _attentionNeed += PET_ATTENTION_RATE * deltaSeconds;
  _attentionNeed = constrain(_attentionNeed, 0.0f, 100.0f);

  // Energy regenerates slowly
  _energy += PET_ENERGY_REGEN * deltaSeconds;
  _energy = constrain(_energy, 0.0f, 100.0f);
}

// ============================================================================
// Decide State Based on Needs
// ============================================================================
PetState PetBehavior::decideState() {
  // Very low energy = sleepy
  if (_energy < 20.0f) {
    return PetState::SLEEPY;
  }

  // Very low happiness = sad
  if (_happiness < 25.0f) {
    return PetState::SAD;
  }

  // High attention need = wants attention
  if (_attentionNeed > 70.0f) {
    return PetState::BORED; // Will do attention-seeking behaviors
  }

  // High boredom = bored behaviors
  if (_boredom > 60.0f) {
    return PetState::BORED;
  }

  // High happiness = happy!
  if (_happiness > 70.0f && _energy > 40.0f) {
    return PetState::HAPPY;
  }

  // Medium everything = playful
  if (_happiness > 40.0f && _boredom < 50.0f && _energy > 50.0f) {
    return PetState::PLAYFUL;
  }

  return PetState::IDLE;
}

// ============================================================================
// On Interaction (Touch/Web Command)
// ============================================================================
void PetBehavior::onInteraction() {
  // Big happiness boost!
  _happiness = min(_happiness + 25.0f, 100.0f);

  // Reduce boredom
  _boredom = max(_boredom - 30.0f, 0.0f);

  // Attention satisfied
  _attentionNeed = max(_attentionNeed - 40.0f, 0.0f);

  // Uses some energy
  _energy = max(_energy - 5.0f, 0.0f);

  // Get excited!
  setTemporaryState(PetState::EXCITED, 2000);
}

// ============================================================================
// Set Temporary State
// ============================================================================
void PetBehavior::setTemporaryState(PetState state, unsigned long durationMs) {
  _temporaryState = state;
  _inTemporaryState = true;
  _temporaryStateEnd = millis() + durationMs;
  _currentState = state;

  // Immediately do an action for this state
  performAction();
}

// ============================================================================
// Perform Action Based on State
// ============================================================================
void PetBehavior::performAction() {
  switch (_currentState) {
  case PetState::HAPPY:
    doHappyAction();
    break;
  case PetState::BORED:
    doBoredAction();
    break;
  case PetState::SLEEPY:
    doSleepyAction();
    break;
  case PetState::SAD:
    doSadAction();
    break;
  case PetState::EXCITED:
    doExcitedAction();
    break;
  case PetState::PLAYFUL:
    doPlayfulAction();
    break;
  case PetState::IDLE:
  default:
    doIdleAction();
    break;
  }
}

// ============================================================================
// Happy Actions
// ============================================================================
void PetBehavior::doHappyAction() {
  int action = random(4);
  switch (action) {
  case 0:
    _face.setMood(Mood::HAPPY);
    _legs.wiggle();
    break;
  case 1:
    _face.setMood(Mood::HAPPY);
    _face.blink();
    break;
  case 2:
    _face.setMood(Mood::EXCITED);
    break;
  case 3:
    _face.setMood(Mood::NORMAL);
    _legs.wave();
    break;
  }
  _energy -= 3.0f;
}

// ============================================================================
// Bored Actions (seeking attention)
// ============================================================================
void PetBehavior::doBoredAction() {
  int action = random(5);
  switch (action) {
  case 0:
    _face.setMood(Mood::LOOK_LEFT);
    break;
  case 1:
    _face.setMood(Mood::LOOK_RIGHT);
    break;
  case 2:
    _face.setMood(Mood::SLEEPY);
    break;
  case 3:
    _legs.stretch();
    _face.setMood(Mood::NORMAL);
    break;
  case 4:
    _legs.wave();
    _face.setMood(Mood::LOOK_UP);
    break;
  }
}

// ============================================================================
// Sleepy Actions
// ============================================================================
void PetBehavior::doSleepyAction() {
  int action = random(3);
  switch (action) {
  case 0:
    _face.setMood(Mood::SLEEPY);
    break;
  case 1:
    _face.setMood(Mood::SLEEPY);
    _legs.sit();
    break;
  case 2:
    // Yawn effect - blink slowly
    _face.blink();
    break;
  }
}

// ============================================================================
// Sad Actions
// ============================================================================
void PetBehavior::doSadAction() {
  int action = random(3);
  switch (action) {
  case 0:
    _face.setMood(Mood::SAD);
    break;
  case 1:
    _face.setMood(Mood::SAD);
    _legs.bow();
    break;
  case 2:
    _face.setMood(Mood::LOOK_DOWN);
    break;
  }
}

// ============================================================================
// Excited Actions (just got touched!)
// ============================================================================
void PetBehavior::doExcitedAction() {
  int action = random(4);
  switch (action) {
  case 0:
    _face.setMood(Mood::EXCITED);
    _legs.wiggle();
    break;
  case 1:
    _face.setMood(Mood::SURPRISED);
    break;
  case 2:
    _face.setMood(Mood::HAPPY);
    _legs.dance();
    break;
  case 3:
    _face.setMood(Mood::EXCITED);
    _legs.shake();
    break;
  }
  _energy -= 5.0f;
}

// ============================================================================
// Playful Actions
// ============================================================================
void PetBehavior::doPlayfulAction() {
  int action = random(5);
  switch (action) {
  case 0:
    _face.setMood(Mood::NORMAL);
    _face.blink();
    break;
  case 1:
    _face.winkLeft(); // Proper wink animation!
    break;
  case 2:
    _face.winkRight(); // Proper wink animation!
    break;
  case 3:
    _legs.tiltLeft();
    delay(300);
    _legs.tiltRight();
    delay(300);
    _legs.stand();
    break;
  case 4:
    _face.setMood(Mood::LOOK_LEFT);
    delay(500);
    _face.setMood(Mood::LOOK_RIGHT);
    break;
  }
  _energy -= 2.0f;
}

// ============================================================================
// Idle Actions (neutral state)
// ============================================================================
void PetBehavior::doIdleAction() {
  int action = random(4);
  switch (action) {
  case 0:
    _face.setMood(Mood::NORMAL);
    break;
  case 1:
    _face.blink();
    break;
  case 2:
    // Subtle look around
    _face.setMood(random(2) ? Mood::LOOK_LEFT : Mood::LOOK_RIGHT);
    break;
  case 3:
    // Do nothing, stay still
    break;
  }
}

// ============================================================================
// Random Events (happen occasionally regardless of state)
// ============================================================================
void PetBehavior::doRandomEvent() {
  int event = random(6);
  switch (event) {
  case 0:
    // Random blink
    _face.blink();
    break;
  case 1:
    // Look around
    _face.setMood(Mood::LOOK_LEFT);
    break;
  case 2:
    _face.setMood(Mood::LOOK_RIGHT);
    break;
  case 3:
    // Stretch
    _legs.stretch();
    break;
  case 4:
    // Small wiggle
    _legs.wiggle();
    break;
  case 5:
    // Look up
    _face.setMood(Mood::LOOK_UP);
    break;
  }
}
