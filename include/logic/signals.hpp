#pragma once

enum class STATES { LOW, HIGH, UNKNOWN, HIGH_IMPEDANCE };

enum class EDGE { RISING, FALLING, NONE };

class Signal {
public:
  explicit Signal(STATES state = STATES::UNKNOWN);

  STATES getSignal() const;
  bool setSignal(STATES newState);
  EDGE getEdge() const;

private:
  STATES state;
  STATES previousState;
};