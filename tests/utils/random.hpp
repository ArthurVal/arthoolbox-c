#pragma once

#include <iostream>
#include <random>
#include <string>

#include "gtest/gtest.h"

namespace utils {

/// Create one local generator per test, before the sampling loop.
/// Each instance starts at the beginning of the current GoogleTest seed's
/// sequence. Replay with --gtest_random_seed=N or GTEST_RANDOM_SEED=N.
class Random {
 public:
  Random() : Random(testing::UnitTest::GetInstance()->random_seed()) {}

  /// Draw from the inclusive interval [low, high]. Requires low <= high.
  /// Use matching integer types supported by std::uniform_int_distribution.
  template <class Int>
  auto UniformInt(Int low, Int high) -> Int {
    return std::uniform_int_distribution<Int>(low, high)(engine_);
  }

  /// Use the same stream with standard distributions and std::shuffle.
  auto Engine() -> std::mt19937 & { return engine_; }

 private:
  explicit Random(int seed)
      : engine_(seed),
        trace_(__FILE__, __LINE__,
               "--gtest_random_seed=" + std::to_string(seed)) {
    std::cout << "GoogleTest seed = " << seed << std::endl;
  }

  std::mt19937 engine_;
  // Keep the replay flag in failure reports until the test leaves this scope.
  testing::ScopedTrace trace_;
};

} // namespace utils
