#include "logic/gates.hpp"
#include <array>
#include <cassert>
#include <cstddef>
#include <iostream>

int main() {
  using S = STATES;

  constexpr S L = S::LOW;
  constexpr S H = S::HIGH;
  constexpr S X = S::UNKNOWN;
  constexpr S Z = S::HIGH_IMPEDANCE;

  constexpr std::array<S, 4> inputs = {L, H, X, Z};

  using TruthTable = std::array<std::array<S, 4>, 4>;

  constexpr std::array<S, 4> expected_not = {H, L, X, X};

  constexpr TruthTable expected_and = {
      {{L, L, L, L}, {L, H, X, X}, {L, X, X, X}, {L, X, X, X}}};

  constexpr TruthTable expected_or = {
      {{L, H, X, X}, {H, H, H, H}, {X, H, X, X}, {X, H, X, X}}};

  constexpr TruthTable expected_nand = {
      {{H, H, H, H}, {H, L, X, X}, {H, X, X, X}, {H, X, X, X}}};

  constexpr TruthTable expected_nor = {
      {{H, L, X, X}, {L, L, L, L}, {X, L, X, X}, {X, L, X, X}}};

  constexpr TruthTable expected_xor = {
      {{L, H, X, X}, {H, L, X, X}, {X, X, X, X}, {X, X, X, X}}};

  constexpr TruthTable expected_xnor = {
      {{H, L, X, X}, {L, H, X, X}, {X, X, X, X}, {X, X, X, X}}};

  // Test NOT gate
  for (std::size_t i = 0; i < inputs.size(); ++i) {
    assert(Logic::NOT(inputs[i]) == expected_not[i]);
  }

  // Test binary gates
  for (std::size_t i = 0; i < inputs.size(); ++i) {
    for (std::size_t j = 0; j < inputs.size(); ++j) {
      const S a = inputs[i];
      const S b = inputs[j];

      assert(Logic::AND(a, b) == expected_and[i][j]);
      assert(Logic::OR(a, b) == expected_or[i][j]);
      assert(Logic::NAND(a, b) == expected_nand[i][j]);
      assert(Logic::NOR(a, b) == expected_nor[i][j]);
      assert(Logic::XOR(a, b) == expected_xor[i][j]);
      assert(Logic::XNOR(a, b) == expected_xnor[i][j]);
    }
  }

  std::cout << "All 100 gate tests passed.\n";

  return 0;
}