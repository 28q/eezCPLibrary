#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SameParityClassRepairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SameParityClassRepairs.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ParityClassPlan {
  int changes, even, odd;
};
inline ParityClassPlan same_parity_class_repairs(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using E = std::pair<int, int>;
  std::array<std::map<int, int>, 2> cnt;
  for (int i = 0; i < static_cast<int>(a.size()); ++i) {
    ++cnt[i % 2][a[i]];
  }
  std::array<std::vector<E>, 2> top;
  for (int s = 0; s < 2; ++s) {
    auto &v = top[s];
    for (auto [x, k] : cnt[s]) {
      v.emplace_back(k, x);
    }
    int fresh = 0;
    while (v.size() < 2) {
      while (cnt[s].contains(fresh)) {
        ++fresh;
      }
      v.emplace_back(0, fresh++);
    }
    std::sort(v.begin(), v.end(), std::greater<E>());
    v.resize(2);
  }
  int n = static_cast<int>(a.size());
  ParityClassPlan best{n + 1, 0, 1};
  for (auto [u, x] : top[0]) {
    for (auto [v, y] : top[1]) {
      if (x != y && n - u - v < best.changes) {
        best = {n - u - v, x, y};
      }
    }
  }
  return best;
}
} // namespace eez::daily
