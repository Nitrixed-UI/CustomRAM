#include "logic/multiplexer.hpp"

#include <array>
#include <stdexcept>

int main() {
  using S = STATES;

  const std::array single{S::HIGH_IMPEDANCE};
  if (GeneralMUX(single, {}) != single.front()) {
    return 1;
  }

  for (std::size_t index = 0; index < 8; ++index) {
    std::array<S, 8> inputs{};
    inputs.fill(S::LOW);
    inputs[index] = S::HIGH;
    const std::array selectors{
        index & 1 ? S::HIGH : S::LOW,
        index & 2 ? S::HIGH : S::LOW,
        index & 4 ? S::HIGH : S::LOW,
    };
    if (GeneralMUX(inputs, selectors) != S::HIGH) {
      return 1;
    }
  }

  const std::array three{S::LOW, S::LOW, S::LOW};
  const std::array oneSelector{S::LOW};
  const auto rejects = [](std::span<const S> inputs,
                          std::span<const S> selectors) {
    try {
      GeneralMUX(inputs, selectors);
    } catch (const std::invalid_argument &) {
      return true;
    }
    return false;
  };

  return rejects({}, {}) && rejects(three, oneSelector) &&
                 rejects(single, oneSelector)
             ? 0
             : 1;
}
