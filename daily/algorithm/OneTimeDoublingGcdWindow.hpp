#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneTimeDoublingGcdWindow.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneTimeDoublingGcdWindow.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct DoubledGcdWindow {
  std::int64_t score;
  int left, right;
  bool doubled;
};
// If doubled, double exactly the entries with minimum power of two on [left,right).
inline DoubledGcdWindow one_time_doubling_gcd_window(const std::vector<int> &a, int k) {
  if (k < 0) {
    throw std::invalid_argument("negative doubling budget");
  }
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many values");
  }
  std::vector<std::pair<int, int>> old, cur;
  std::array<std::vector<int>, std::numeric_limits<unsigned>::digits> seen;
  DoubledGcdWindow best{0, 0, 0, false};
  for (int r = 0; r < static_cast<int>(a.size()); ++r) {
    if (a[r] <= 0) {
      throw std::invalid_argument("positive values required");
    }
    seen[std::countr_zero(static_cast<unsigned>(a[r]))].push_back(r);
    cur.clear();
    const auto append = [&](int g, int earliest) {
      if (cur.empty() || cur.back().first != g) {
        cur.emplace_back(g, earliest);
      }
    };
    for (auto [g, l] : old) {
      append(std::gcd(g, a[r]), l);
    }
    append(a[r], r);
    for (std::size_t j = 0; j < cur.size(); ++j) {
      auto [g, l] = cur[j];
      const int stop = j + 1 == cur.size() ? r + 1 : cur[j + 1].second;
      auto score = std::int64_t(g) * (r - l + 1);
      if (score > best.score) {
        best = {score, l, r + 1, false};
      }
      const auto &v = seen[std::countr_zero(static_cast<unsigned>(g))];
      if (v.size() > static_cast<std::size_t>(k)) {
        l = std::max(l, 1 + v[v.size() - 1 - static_cast<std::size_t>(k)]);
      }
      if (l >= stop) {
        continue;
      }
      score = std::int64_t(2) * g * (r - l + 1);
      if (score > best.score) {
        best = {score, l, r + 1, true};
      }
    }
    cur.swap(old);
  }
  return best;
}
} // namespace eez::daily
