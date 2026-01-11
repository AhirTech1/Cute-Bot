// ============================================================================
// CuteBot - Pet Behavior System
// ============================================================================
// Autonomous pet-like behavior with internal needs and self-driven actions
// ============================================================================

#ifndef PET_BEHAVIOR_H
#define PET_BEHAVIOR_H

#include "Face.h"
#include "LegController.h"
#include <Arduino.h>


// ============================================================================
// Pet States
// ============================================================================
enum class PetState {
  IDLE,    // Just chilling
  HAPPY,   // Feeling good!
  BORED,   // Needs stimulation
  SLEEPY,  // Low energy
  SAD,     // Needs attention
  EXCITED, // Just got interaction!
  PLAYFUL  // Feeling frisky
};

// ============================================================================
// Pet Behavior Class
// ============================================================================
class PetBehavior {
public:
  PetBehavior(Face &face, LegController &legs);

  // Main update - call every frame
  void update();

  // Called when user interacts (touch, web command)
  void onInteraction();

  // Force a specific state temporarily
  void setTemporaryState(PetState state, unsigned long durationMs = 3000);

  // Get current state for debugging
  PetState getCurrentState() const { return _currentState; }

  // Get need values (0-100)
  float getHappiness() const { return _happiness; }
  float getBoredom() const { return _boredom; }
  float getEnergy() const { return _energy; }
  float getAttention() const { return _attentionNeed; }

private:
  Face &_face;
  LegController &_legs;

  // Internal needs (0.0 - 100.0)
  float _happiness;
  float _boredom;
  float _energy;
  float _attentionNeed;

  // State machine
  PetState _currentState;
  PetState _temporaryState;
  bool _inTemporaryState;
  unsigned long _temporaryStateEnd;

  // Timing
  unsigned long _lastUpdate;
  unsigned long _lastAction;
  unsigned long _lastStateChange;
  unsigned long _lastRandomEvent;

  // Internal methods
  void updateNeeds(float deltaSeconds);
  PetState decideState();
  void performAction();
  void doRandomEvent();

  // Action helpers
  void doHappyAction();
  void doBoredAction();
  void doSleepyAction();
  void doSadAction();
  void doExcitedAction();
  void doPlayfulAction();
  void doIdleAction();
};

#endif // PET_BEHAVIOR_H
