// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeLineRotationPuzzle.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeLineRotationPuzzle.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>

namespace eez::daily::board {
namespace three_rotation_detail {
using A = std::array<int, 9>;
inline int index(const A &a) {
  int k = 0;
  for (int i = 0; i < 9; ++i) {
    int s = 0;
    for (int j = i + 1; j < 9; ++j) {
      s += a[j] < a[i];
    }
    k = k * (9 - i) + s;
  }
  return k;
}
inline void step(A &a, int d, bool inv) {
  int i = d < 3 ? 3 * d : d - 3, j = i + (d < 3 ? 1 : 3), k = j + (d < 3 ? 1 : 3);
  if ((d >= 3) != inv) {
    int t = a[i];
    a[i] = a[j];
    a[j] = a[k];
    a[k] = t;
  } else {
    int t = a[k];
    a[k] = a[j];
    a[j] = a[i];
    a[i] = t;
  }
}
inline const std::vector<signed char> &table() {
  static const auto d = []() {
    std::vector<signed char> parent(362880, -1);
    std::vector<A> q{A{1, 2, 3, 4, 5, 6, 7, 8, 9}};
    parent[0] = 6;
    for (std::size_t i = 0; i < q.size(); ++i) {
      for (int t = 0; t < 6; ++t) {
        auto a = q[i];
        step(a, t, true);
        int k = index(a);
        if (parent[k] < 0) {
          parent[k] = static_cast<signed char>(t);
          q.push_back(a);
        }
      }
    }
    return parent;
  }();
  return d;
}
} // namespace three_rotation_detail
inline std::optional<std::vector<int>> three_line_rotation_puzzle(std::array<int, 9> a) {
  std::array<bool, 10> seen{};
  for (int v : a) {
    if (v < 1 || v > 9 || seen[v]) {
      throw std::invalid_argument("permutation");
    }
    seen[v] = true;
  }
  const auto &d = three_rotation_detail::table();
  int k = three_rotation_detail::index(a);
  if (d[k] < 0) {
    return {};
  }
  std::vector<int> q;
  while (k) {
    int t = d[k];
    q.push_back(t);
    three_rotation_detail::step(a, t, false);
    k = three_rotation_detail::index(a);
  }
  return q;
}
} // namespace eez::daily::board
