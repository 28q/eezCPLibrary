#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularStaircaseAdditions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularStaircaseAdditions.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// Place (1,2,...,N) starting at any position, wrapping. Each count is forced.
inline std::optional<std::vector<std::int64_t>>
circular_staircase_additions(const std::vector<int> &p, const std::vector<int> &q) {
  if (p.size() != q.size()) {
    throw std::invalid_argument("lengths differ");
  }
  if (p.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many values");
  }
  const int n = static_cast<int>(p.size());
  if (!n) {
    return std::vector<std::int64_t>{};
  }
  std::vector<std::int64_t> d(n), out(n);
  std::int64_t sum = 0;
  for (int i = 0; i < n; ++i) {
    d[i] = std::int64_t(q[i]) - p[i];
    if (d[i] < 0) {
      return std::nullopt;
    }
    sum += d[i];
  }
  const auto volume = std::int64_t(n) * (n + 1) / 2;
  if (sum % volume) {
    return std::nullopt;
  }
  const auto moves = sum / volume;
  for (int i = 0; i < n; ++i) {
    const auto z = moves - (d[i] - d[i ? i - 1 : n - 1]);
    if (z < 0 || z % n) {
      return std::nullopt;
    }
    out[i] = z / n;
  }
  return out;
}
} // namespace eez::daily
