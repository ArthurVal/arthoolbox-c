#pragma once

#include <ostream>

#include "atb/logging/level.h"

auto operator<<(std::ostream &os, ATB_LOG_LVL lvl) -> std::ostream &;
