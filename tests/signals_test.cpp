#include "logic/signals.hpp"
#include <cassert>

int main() {
  // Test cases

  Signal t1;
  assert(t1.getSignal() == STATES::UNKNOWN);

  Signal t2(STATES::HIGH);
  assert(t2.getSignal() == STATES::HIGH);

  Signal t3(STATES::LOW);
  assert(t3.getEdge() == EDGE::NONE);

  Signal t4(STATES::HIGH);
  t4.setSignal(STATES::LOW);
  assert(t4.getEdge() == EDGE::FALLING);

  Signal t5(STATES::HIGH);
  t5.setSignal(STATES::HIGH);
  assert(t5.getEdge() == EDGE::NONE);

  Signal t6(STATES::LOW);
  t6.setSignal(STATES::HIGH);
  assert(t6.getEdge() == EDGE::RISING);

  Signal t7(STATES::UNKNOWN);
  t7.setSignal(STATES::HIGH);
  assert(t7.getEdge() == EDGE::NONE);

  Signal t8(STATES::HIGH);
  t8.setSignal(STATES::HIGH_IMPEDANCE);
  assert(t8.getEdge() == EDGE::NONE);

  return 0;
}