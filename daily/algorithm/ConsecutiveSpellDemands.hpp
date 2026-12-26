#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveSpellDemands.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveSpellDemands.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct RampSpellPlan {
  std::int64_t mana;
  std::vector<std::pair<std::int64_t, std::int64_t>> runs;
};
// At integer time t, strength is 0 when idle, or 1 when restarting, or previous strength + 1 when
// continuing. Charge mana equal to strength on each active tick. Demands impose LOWER bounds.
inline RampSpellPlan consecutive_spell_demands(const std::vector<std::pair<int, int>> &demands) {
  if (demands.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many demands");
  }
  using I = std::int64_t;
  std::vector<std::pair<I, I>> ranges;
  for (auto [t, p] : demands) {
    if (p < 0) {
      throw std::invalid_argument("negative demand");
    }
    if (p) {
      ranges.emplace_back(I(t) - p + 1, I(t) + 1);
    }
  }
  std::sort(ranges.begin(), ranges.end());
  RampSpellPlan out{0, {}};
  for (auto [l, r] : ranges) {
    if (out.runs.empty() || out.runs.back().second <= l) {
      out.runs.emplace_back(l, r);
    } else {
      out.runs.back().second = std::max(out.runs.back().second, r);
    }
  }
  for (auto [l, r] : out.runs) {
    const I len = r - l;
    const I a = len % 2 == 0 ? len / 2 : len, b = len % 2 == 0 ? len + 1 : (len + 1) / 2;
    if (a > (std::numeric_limits<I>::max() - out.mana) / b) {
      throw std::overflow_error("total mana exceeds int64");
    }
    out.mana += a * b;
  }
  return out;
}
} // namespace eez::daily
