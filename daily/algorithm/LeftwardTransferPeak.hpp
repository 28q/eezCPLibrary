#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftwardTransferPeak.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftwardTransferPeak.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct LeftwardTransferPeak {
  int peak;
  std::vector<std::int64_t> crossings;
};
// crossings[i] units travel from i+1 to i; execute edges from right to left.
inline LeftwardTransferPeak leftward_transfer_peak(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many values");
  }
  const int n = static_cast<int>(a.size());
  int h = 0;
  std::int64_t pref = 0;
  for (int i = 0; i < n; ++i) {
    if (a[i] < 0) {
      throw std::invalid_argument("nonnegative stock required");
    }
    pref += a[i];
    h = std::max(h, static_cast<int>((pref + i) / (i + 1)));
  }
  std::vector<std::int64_t> moved(n ? n - 1 : 0);
  std::int64_t incoming = 0;
  for (int i = n - 1; i > 0; --i) {
    incoming = std::max<std::int64_t>(0, a[i] + incoming - h);
    moved[i - 1] = incoming;
  }
  return {h, std::move(moved)};
}
} // namespace eez::daily
