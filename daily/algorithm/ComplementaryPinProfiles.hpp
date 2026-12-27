// https://28q.github.io/eezCPLibrary/daily/algorithm/ComplementaryPinProfiles.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComplementaryPinProfiles.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct PinProfilePairs {
  std::vector<std::size_t> degree;
  std::uint64_t total;
};
inline PinProfilePairs complementary_pin_profiles(const std::vector<Bits> &v) {
  PinProfilePairs ans{std::vector<std::size_t>(v.size()), 0};
  if (v.empty()) {
    return ans;
  }
  auto [h, w] = detail::bits(v[0]);
  if (h < 2 || w < 1) {
    throw std::invalid_argument("pin size");
  }
  std::array<std::vector<std::size_t>, 2> group;
  std::vector<std::vector<int>> height;
  for (std::size_t i = 0; i < v.size(); ++i) {
    auto &a = v[i];
    if (detail::bits(a) != detail::Shape{h, w}) {
      throw std::invalid_argument("pin dimensions");
    }
    bool upper = a[0][0] == '1';
    group[upper].push_back(i);
    height.emplace_back(w);
    for (int c = 0; c < w; ++c) {
      if ((a[0][c] == '1') != upper || (a[h - 1][c] == '1') == upper) {
        throw std::invalid_argument("pin base");
      }
      bool gap = false;
      for (int k = 1; k < h - 1; ++k) {
        int r = upper ? k : h - 1 - k;
        if (a[r][c] == '0') {
          gap = true;
        } else if (gap) {
          throw std::invalid_argument("pin overhang");
        } else {
          ++height.back()[c];
        }
      }
    }
  }
  for (auto i : group[0]) {
    for (auto j : group[1]) {
      bool ok = true;
      for (int c = 0; c < w; ++c) {
        if (height[i][c] > h - 2 - height[j][c]) {
          ok = false;
          break;
        }
      }
      if (ok) {
        if (ans.total == UINT64_MAX) {
          throw std::overflow_error("pin pairs");
        }
        ++ans.total;
        ++ans.degree[i];
        ++ans.degree[j];
      }
    }
  }
  return ans;
}
} // namespace eez::daily::board
