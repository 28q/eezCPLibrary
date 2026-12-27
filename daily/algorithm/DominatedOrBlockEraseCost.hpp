// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DominatedOrBlockEraseCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DominatedOrBlockEraseCost.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::int64_t> dominated_or_block_erase_cost(const std::vector<int> &a,
                                                                 const std::vector<int> &target,
                                                                 int k, int block, int single) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k <= 0 || block < 0 || single < 0) {
    throw std::invalid_argument("invalid operations");
  }
  if (std::set<int>(a.begin(), a.end()).size() != a.size()) {
    throw std::invalid_argument("source values must differ");
  }
  using I = std::int64_t;
  int n = (int)a.size();
  std::vector<int> keep{-1};
  std::size_t cur = 0;
  for (int i = 0; i < n; ++i) {
    if (cur < target.size() && a[i] == target[cur]) {
      keep.push_back(i);
      ++cur;
    }
  }
  if (cur != target.size()) {
    return std::nullopt;
  }
  keep.push_back(n);
  I cost = 0;
  for (std::size_t j = 1; j < keep.size(); ++j) {
    int left = keep[j - 1], right = keep[j], len = right - left - 1;
    if (!len) {
      continue;
    }
    int top = *std::max_element(a.begin() + left + 1, a.begin() + right);
    bool need = (left < 0 || a[left] < top) && (right == n || a[right] < top);
    if (need && len < k) {
      return std::nullopt;
    }
    int blocks = I(block) < I(k) * single ? len / k : int(need);
    cost += I(blocks) * block + I(len - blocks * k) * single;
  }
  return cost;
}
} // namespace eez::daily
