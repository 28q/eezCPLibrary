#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForwardTrampolinePasses.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ForwardTrampolinePasses.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct TrampolinePassPlan {
  std::int64_t passes;
  std::vector<std::int64_t> start;
};
inline TrampolinePassPlan forward_trampoline_passes(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = static_cast<int>(a.size());
  std::vector<std::int64_t> diff(n + 2), starts(n);
  std::int64_t visits = 0, sum = 0;
  for (int i = 0; i < n; ++i) {
    if (a[i] < 1) {
      throw std::invalid_argument("nonpositive spring");
    }
    visits += diff[i];
    auto need = std::int64_t(a[i]) - 1;
    starts[i] = std::max<std::int64_t>(0, need - visits);
    sum += starts[i];
    auto extra = std::max<std::int64_t>(0, visits - need);
    diff[i + 1] += extra;
    diff[i + 2] -= extra;
    if (a[i] >= 2 && i + 2 < n) {
      ++diff[i + 2];
      auto stop = std::min<std::int64_t>(n, std::int64_t(i) + a[i] + 1);
      --diff[stop];
    }
  }
  return {sum, starts};
}
} // namespace eez::daily
