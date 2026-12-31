#include "logic/gates.hpp"

STATES Logic::NOT(STATES input) {
  if (input == STATES::HIGH) {
    return STATES::LOW;
  }

  if (input == STATES::LOW) {
    return STATES::HIGH;
  }

  return STATES::UNKNOWN;
}

STATES Logic::AND(STATES a, STATES b) {
  if (a == STATES::HIGH && b == STATES::HIGH) {
    return STATES::HIGH;
  }

  if (a == STATES::LOW || b == STATES::LOW) {
    return STATES::LOW;
  }

  return STATES::UNKNOWN;
}

STATES Logic::OR(STATES a, STATES b) {
  if (a == STATES::LOW && b == STATES::LOW) {
    return STATES::LOW;
  }

  if (a == STATES::HIGH || b == STATES::HIGH) {
    return STATES::HIGH;
  }

  return STATES::UNKNOWN;
}

STATES Logic::NAND(STATES a, STATES b) { return NOT(AND(a, b)); }

STATES Logic::NOR(STATES a, STATES b) { return NOT(OR(a, b)); }

STATES Logic::XOR(STATES a, STATES b) {
  if (a == STATES::HIGH && b == STATES::LOW) {
    return STATES::HIGH;
  }

  if (a == STATES::LOW && b == STATES::HIGH) {
    return STATES::HIGH;
  }

  if (a == STATES::LOW && b == STATES::LOW) {
    return STATES::LOW;
  }

  if (a == STATES::HIGH && b == STATES::HIGH) {
    return STATES::LOW;
  }

  return STATES::UNKNOWN;
}

STATES Logic::XNOR(STATES a, STATES b) { return NOT(XOR(a, b)); }