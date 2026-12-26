#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentEqualShiftOrdering.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentEqualShiftOrdering.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// net_shift[i] is added to positions i and i+1; negative is subtraction.
inline std::optional<std::vector<std::int64_t>>
adjacent_equal_shift_ordering(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many values");
  }
  const int n = static_cast<int>(a.size());
  if (n <= 1) {
    return std::vector<std::int64_t>{};
  }
  std::int64_t alt = 0;
  for (int i = 0; i < n; ++i) {
    alt += (i % 2 ? -std::int64_t(a[i]) : std::int64_t(a[i]));
  }
  if (n % 2 == 0 && alt > 0) {
    return std::nullopt;
  }
  // Odd length: constant target alt. Even length: 0,...,0,-alt.
  const std::int64_t base = n % 2 ? alt : 0;
  std::vector<std::int64_t> shifts(n - 1);
  std::int64_t prev = 0;
  for (int i = 0; i + 1 < n; ++i) {
    shifts[i] = base - a[i] - prev;
    prev = shifts[i];
  }
  return shifts;
}
} // namespace eez::daily
