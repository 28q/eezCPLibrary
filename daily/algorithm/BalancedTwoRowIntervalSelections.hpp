// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedTwoRowIntervalSelections.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedTwoRowIntervalSelections.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> balanced_two_row_interval_selections(const std::vector<int> &upper,
                                                             const std::vector<int> &lower) {
  using I = std::int64_t;
  constexpr int mod = 1000000007;
  if (upper.size() != lower.size()) {
    throw std::invalid_argument("row lengths differ");
  }
  if (upper.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("row too long");
  }
  std::map<I, int> dp;
  std::vector<int> out;
  for (std::size_t i = 0; i < upper.size(); ++i) {
    std::map<I, int> next;
    auto add = [&](I k, int v) {
      int &z = next[k];
      z += v;
      if (z >= mod) {
        z -= mod;
      }
    };
    I x = upper[i], y = -I(lower[i]);
    add(x, 1);
    add(y, 1);
    for (auto [z, v] : dp) {
      add(z + x, v);
      add(z + y, v);
    }
    auto it = next.find(0);
    out.push_back(it == next.end() ? 0 : it->second);
    dp.swap(next);
  }
  return out;
}
} // namespace eez::daily
