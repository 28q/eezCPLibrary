// https://28q.github.io/eezCPLibrary/daily/algorithm/MitmGridXorPaths.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MitmGridXorPaths.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <unordered_map>
namespace eez::daily::board {
inline std::uint64_t mitm_grid_xor_paths(const Matrix &a, std::uint32_t target) {
  auto [h, w] = detail::shape(a);
  if (h < 1 || w < 1 || h > 20 || w > 20) {
    throw std::invalid_argument("size 1..20");
  }
  int mid = (h + w - 2) / 2;
  std::vector<std::unordered_map<std::uint32_t, std::uint64_t>> occ(h);
  auto front = [&](auto &&self, int r, int c, std::uint32_t val) -> void {
    val ^= static_cast<std::uint32_t>(a[r][c]);
    if (r + c == mid) {
      ++occ[r][val];
      return;
    }
    if (r + 1 < h) {
      self(self, r + 1, c, val);
    }
    if (c + 1 < w) {
      self(self, r, c + 1, val);
    }
  };
  front(front, 0, 0, 0);
  std::uint64_t ans = 0;
  auto back = [&](auto &&self, int r, int c, std::uint32_t val) -> void {
    if (r + c == mid) {
      auto it = occ[r].find(val ^ target);
      if (it != occ[r].end()) {
        ans += it->second;
      }
      return;
    }
    val ^= static_cast<std::uint32_t>(a[r][c]);
    if (r) {
      self(self, r - 1, c, val);
    }
    if (c) {
      self(self, r, c - 1, val);
    }
  };
  back(back, h - 1, w - 1, 0);
  return ans;
}
} // namespace eez::daily::board
