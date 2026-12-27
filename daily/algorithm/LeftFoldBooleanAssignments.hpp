// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftFoldBooleanAssignments.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftFoldBooleanAssignments.hpp.html
#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
enum class BooleanFoldOp { And, Or };
inline std::array<std::uint64_t, 2>
left_fold_boolean_assignments(const std::vector<BooleanFoldOp> &ops) {
  if (ops.size() > 62) {
    throw std::length_error("exact count requires <=62 operators");
  }
  std::uint64_t f = 1, t = 1;
  for (auto x : ops) {
    switch (x) {
    case BooleanFoldOp::And:
      f = 2 * f + t;
      break;
    case BooleanFoldOp::Or:
      t = f + 2 * t;
      break;
    default:
      throw std::invalid_argument("unknown operator");
    }
  }
  return {f, t};
}
} // namespace eez::daily
