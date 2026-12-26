#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DualResourceEnemyPrefix.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DualResourceEnemyPrefix.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct DualResourcePrefix {
  int defeated, health, magic;
};
inline DualResourcePrefix dual_resource_enemy_prefix(const std::vector<std::pair<int, int>> &a,
                                                     int health, int magic) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (health < 0 || magic < 0) {
    throw std::invalid_argument("negative resource");
  }
  for (auto [x, y] : a) {
    if (x < 0 || y < 0) {
      throw std::invalid_argument("negative cost");
    }
  }
  bool swap = health > magic;
  int b = std::min(health, magic), other = std::max(health, magic);
  if (b > 2000000) {
    throw std::length_error("smaller capacity exceeds supported domain");
  }
  std::vector<int> d(b + 1, -1), next(b + 1);
  d[0] = other;
  DualResourcePrefix best{0, health, magic};
  for (int i = 0; i < (int)a.size(); ++i) {
    auto [small, big] = a[i];
    if (swap) {
      std::swap(small, big);
    }
    std::fill(next.begin(), next.end(), -1);
    for (int j = 0; j <= b; ++j) {
      if (d[j] >= 0) {
        if (small <= b - j) {
          next[j + small] = std::max(next[j + small], d[j]);
        }
        if (big <= d[j]) {
          next[j] = std::max(next[j], d[j] - big);
        }
      }
    }
    int k = 0;
    while (k <= b && next[k] < 0) {
      ++k;
    }
    if (k > b) {
      break;
    }
    best = {i + 1, swap ? next[k] : b - k, swap ? b - k : next[k]};
    d.swap(next);
  }
  return best;
}
} // namespace eez::daily
