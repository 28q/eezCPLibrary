// https://28q.github.io/eezCPLibrary/daily/algorithm/PinnedRegularBinaryBoard.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PinnedRegularBinaryBoard.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::vector<Cell> pinned_regular_binary_board(int n, int k,
                                                     const std::vector<Cell> &required) {
  if (n <= 0 || k < 0 || k > n || required.size() > std::size_t(k)) {
    throw std::invalid_argument("counts");
  }
  std::vector<unsigned char> chosen(n);
  std::vector<int> d;
  for (auto [r, c] : required) {
    if (r < 0 || r >= n || c < 0 || c >= n) {
      throw std::out_of_range("pin");
    }
    int z = c >= r ? c - r : n - (r - c);
    if (!chosen[z]) {
      chosen[z] = 1;
      d.push_back(z);
    }
  }
  for (int i = 0; int(d.size()) < k; ++i) {
    if (!chosen[i]) {
      d.push_back(i);
    }
  }
  std::vector<Cell> ans;
  for (int z : d) {
    for (int r = 0; r < n; ++r) {
      ans.push_back({r, r >= n - z ? r - (n - z) : r + z});
    }
  }
  return ans;
}
} // namespace eez::daily::board
