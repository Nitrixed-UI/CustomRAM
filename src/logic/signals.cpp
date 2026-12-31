#include "logic/signals.hpp"

Signal::Signal(STATES state) : state(state), previousState(state) {}

STATES Signal::getSignal() const { return state; }

bool Signal::setSignal(STATES newState) {
  previousState = state;
  state = newState;

  return previousState != newState;
}

EDGE Signal::getEdge() const {
  if (previousState == STATES::LOW && state == STATES::HIGH) {
    return EDGE::RISING;
  }

  if (previousState == STATES::HIGH && state == STATES::LOW) {
    return EDGE::FALLING;
  }

  return EDGE::NONE;
}