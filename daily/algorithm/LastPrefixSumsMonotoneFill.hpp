#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastPrefixSumsMonotoneFill.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LastPrefixSumsMonotoneFill.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<std::int64_t>>
last_prefix_sums_monotone_fill(int n, const std::vector<int> &s) {
  if (n < 1 || s.empty() || s.size() > static_cast<std::size_t>(n)) {
    throw std::invalid_argument("invalid prefix count");
  }
  if (n > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("too many values");
  }
  const int m = n - static_cast<int>(s.size()) + 1;
  std::int64_t floor = std::int64_t(s.front()) / m, rem = std::int64_t(s.front()) % m;
  if (rem < 0) {
    --floor;
    rem += m;
  }
  std::vector<std::int64_t> x(n);
  for (int i = 0; i < m; ++i) {
    x[i] = floor + (i >= m - rem);
  }
  for (std::size_t i = 1; i < s.size(); ++i) {
    x[m + static_cast<int>(i) - 1] = std::int64_t(s[i]) - s[i - 1];
  }
  if (!std::is_sorted(x.begin(), x.end())) {
    return std::nullopt;
  }
  return x;
}
} // namespace eez::daily
