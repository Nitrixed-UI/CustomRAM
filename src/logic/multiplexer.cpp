#include "logic/multiplexer.hpp"
#include "logic/gates.hpp"
#include <bit>
#include <stdexcept>

STATES MUX2(STATES a, STATES b, STATES select) {
  return Logic::OR(Logic::AND(a, Logic::NOT(select)), Logic::AND(b, select));
}

STATES MUX4(STATES a, STATES b, STATES c, STATES d, STATES select1, STATES select2) {
  STATES ab = MUX2(a, b, select1);
  STATES cd = MUX2(c, d, select1);
  return MUX2(ab, cd, select2);
}

STATES MUX8(STATES a, STATES b, STATES c, STATES d, STATES e, STATES f, STATES g, STATES h, STATES select1, STATES select2, STATES select3) {
  STATES abcd = MUX4(a, b, c, d, select1, select2);
  STATES efgh = MUX4(e, f, g, h, select1, select2);
  return MUX2(abcd, efgh, select3);
}

STATES GeneralMUX(std::span<const STATES> inputs,
                  std::span<const STATES> selects) {
  const std::size_t count = inputs.size();

  // Validate input count
  if (!std::has_single_bit(count)) {
    throw std::invalid_argument(
        "MUX input count must be a nonzero power of two.");
  }

  const auto selectorCount = static_cast<std::size_t>(std::bit_width(count) - 1);
  if (selects.size() != selectorCount) {
    throw std::invalid_argument("Incorrect number of MUX selection bits.");
  }

  // Base cases
  if (count == 1) {
    return inputs[0];
  }

  if (count == 2) {
    return MUX2(inputs[0], inputs[1], selects[0]);
  }

  // Recursive subdivision
  const std::size_t half = count / 2;

  const auto remainingSelects = selects.first(selects.size() - 1);

  const STATES left = GeneralMUX(inputs.first(half), remainingSelects);

  const STATES right = GeneralMUX(inputs.last(half), remainingSelects);

  return MUX2(left, right, selects.back());
}
