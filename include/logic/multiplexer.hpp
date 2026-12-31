#pragma once

#include "signals.hpp"
#include <span>

STATES MUX2(STATES a, STATES b, STATES select);

STATES MUX4(STATES a, STATES b, STATES c, STATES d, STATES select1, STATES select2);

STATES MUX8(STATES a, STATES b, STATES c, STATES d, STATES e, STATES f, STATES g, STATES h, STATES select1, STATES select2, STATES select3);

// Selectors are ordered from least significant to most significant.
STATES GeneralMUX(std::span<const STATES> inputs,
                  std::span<const STATES> selects);
