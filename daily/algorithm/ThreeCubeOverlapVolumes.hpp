// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCubeOverlapVolumes.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCubeOverlapVolumes.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::optional<std::array<std::array<int, 3>, 3>> three_cube_overlap_volumes(int l, int v1,
                                                                                   int v2, int v3) {
  if (l < 1 || l > 7) {
    throw std::invalid_argument("side");
  }
  if (v1 < 0 || v2 < 0 || v3 < 0 ||
      std::int64_t(v1) + 2 * std::int64_t(v2) + 3 * std::int64_t(v3) != 3 * l * l * l) {
    return std::nullopt;
  }
  using A = std::array<int, 3>;
  using K = std::array<int, 4>;
  std::map<K, A> patterns;
  A perm{0, 1, 2};
  do {
    for (int i = 0; i <= l; ++i) {
      for (int j = 0; j <= l; ++j) {
        A a{};
        a[perm[1]] = i;
        a[perm[2]] = i + j;
        auto ov = [&](int p, int q) { return std::max(0, l - std::abs(a[p] - a[q])); };
        K k{ov(0, 1), ov(0, 2), ov(1, 2), std::max(0, l - i - j)};
        patterns.try_emplace(k, a);
      }
    }
  } while (std::next_permutation(perm.begin(), perm.end()));
  for (auto const &[x, a] : patterns) {
    for (auto const &[y, b] : patterns) {
      for (auto const &[z, c] : patterns) {
        int three = x[3] * y[3] * z[3];
        if (three != v3) {
          continue;
        }
        int sum = 0;
        for (int j = 0; j < 3; ++j) {
          sum += x[j] * y[j] * z[j];
        }
        if (sum - 3 * three == v2) {
          return std::array<A, 3>{A{a[0], b[0], c[0]}, A{a[1], b[1], c[1]}, A{a[2], b[2], c[2]}};
        }
      }
    }
  }
  return std::nullopt;
}
} // namespace eez::daily::board
