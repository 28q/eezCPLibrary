// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonEastBuildingVisibility.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CommonEastBuildingVisibility.hpp.html
#pragma once
#include <algorithm>
#include <bit>
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class CommonEastBuildingVisibility {
  int n;
  std::vector<int> depth;
  std::vector<std::vector<int>> jump;

public:
  explicit CommonEastBuildingVisibility(const std::vector<int> &h) {
    if (h.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    n = int(h.size());
    std::vector<int> stack;
    depth.assign(n + 1, 0);
    jump.emplace_back(n + 1, n);
    for (int i = n - 1; i >= 0; --i) {
      while (!stack.empty() && h[stack.back()] < h[i]) {
        stack.pop_back();
      }
      if (!stack.empty()) {
        jump[0][i] = stack.back();
      }
      depth[i] = 1 + depth[jump[0][i]];
      stack.push_back(i);
    }
    for (unsigned b = 1; b < unsigned(std::bit_width(unsigned(n))); ++b) {
      const auto &a = jump.back();
      std::vector<int> w(n + 1);
      for (int j = 0; j <= n; ++j) {
        w[j] = a[a[j]];
      }
      jump.push_back(std::move(w));
    }
  }
  int count(int l, int r) const {
    if (l < 0 || l >= r || r >= n) {
      throw std::out_of_range("ordered observers");
    }
    int i = l + 1;
    for (int b = int(jump.size()) - 1; b >= 0; --b) {
      if (jump[b][i] <= r) {
        i = jump[b][i];
      }
    }
    return depth[jump[0][i]];
  }
};
} // namespace eez::daily
