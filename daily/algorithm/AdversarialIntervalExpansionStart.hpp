// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialIntervalExpansionStart.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialIntervalExpansionStart.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct AdversarialExpansionStart {
  std::int64_t initial = 0;
  int start = -1;
};
inline AdversarialExpansionStart adversarial_interval_expansion_start(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using I = std::int64_t;
  int n = (int)a.size();
  if (!n) {
    return {};
  }
  std::vector<I> suffix(n + 1, 0);
  for (int i = n - 1; i >= 0; --i) {
    if (a[i] < 0) {
      throw std::invalid_argument("negative threshold");
    }
    suffix[i] = std::max(suffix[i + 1], static_cast<I>(a[i]) + i);
  }
  AdversarialExpansionStart out{std::numeric_limits<I>::max(), -1};
  I left = 0;
  for (int i = 0; i < n; ++i) {
    I v = std::max({static_cast<I>(a[i]), left, suffix[i + 1]});
    if (v < out.initial) {
      out = {v, i};
    }
    left = std::max(left, static_cast<I>(a[i]) + n - 1 - i);
  }
  return out;
}
} // namespace eez::daily
