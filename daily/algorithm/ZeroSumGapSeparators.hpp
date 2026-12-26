// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroSumGapSeparators.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroSumGapSeparators.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ZeroSumSeparatorPlan {
  std::int64_t value = 1;
  std::vector<int> before;
};
inline std::optional<ZeroSumSeparatorPlan> zero_sum_gap_separators(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  ZeroSumSeparatorPlan out;
  std::set<I> seen{0};
  I p = 0;
  for (int i = 0; i < (int)a.size(); ++i) {
    I x = a[i];
    if (!x) {
      return std::nullopt;
    }
    out.value += x < 0 ? -x : x;
    p += x;
    if (seen.count(p)) {
      out.before.push_back(i);
      seen.clear();
      seen.insert(0);
      p = x;
    }
    seen.insert(p);
  }
  return out;
}
} // namespace eez::daily
