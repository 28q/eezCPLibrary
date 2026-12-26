#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixDivisibilitySteps.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixDivisibilitySteps.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct PrefixDivisibilityPlan {
  std::int64_t total;
  std::vector<int> uses;
};
inline PrefixDivisibilityPlan prefix_divisibility_steps(const std::vector<int> &a,
                                                        const std::vector<int> &div) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.size() != div.size()) {
    throw std::invalid_argument("different lengths");
  }
  PrefixDivisibilityPlan p{0, std::vector<int>(a.size())};
  for (int i = static_cast<int>(a.size()) - 1; i >= 0; --i) {
    if (div[i] <= 0) {
      throw std::invalid_argument("nonpositive divisor");
    }
    auto rem = (a[i] + p.total) % div[i];
    p.uses[i] = static_cast<int>((div[i] - rem) % div[i]);
    p.total += p.uses[i];
  }
  return p;
}
} // namespace eez::daily
