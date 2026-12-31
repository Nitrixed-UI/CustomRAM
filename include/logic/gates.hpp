#pragma once

#include "signals.hpp"

namespace Logic {
STATES NOT(STATES input);
STATES AND(STATES a, STATES b);
STATES OR(STATES a, STATES b);
STATES NAND(STATES a, STATES b);
STATES NOR(STATES a, STATES b);
STATES XOR(STATES a, STATES b);
STATES XNOR(STATES a, STATES b);
} // namespace Logic