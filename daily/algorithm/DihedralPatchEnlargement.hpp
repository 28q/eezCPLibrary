// https://28q.github.io/eezCPLibrary/daily/algorithm/DihedralPatchEnlargement.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DihedralPatchEnlargement.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::optional<Bits>
dihedral_patch_enlargement(Bits a, const std::vector<std::pair<Bits, Bits>> &rules, int steps,
                           int cap = 4096) {
  if (steps < 0 || cap < 1) {
    throw std::invalid_argument("patch steps");
  }
  auto [h, w] = detail::bits(a);
  if (!h || h != w) {
    throw std::invalid_argument("seed");
  }
  if (h > cap) {
    throw std::length_error("seed size");
  }
  std::array<std::array<int, 512>, 2> table;
  for (auto &v : table) {
    v.fill(-1);
  }
  for (std::size_t j = 0; j < rules.size(); ++j) {
    auto &[input, out] = rules[j];
    auto [n, m] = detail::bits(input);
    if (n != m || (n != 2 && n != 3) || detail::bits(out) != detail::Shape{n + 1, n + 1}) {
      throw std::invalid_argument("patch size");
    }
    for (int f = 0; f < 2; ++f) {
      for (int t = 0; t < 4; ++t) {
        int mask = 0;
        for (int r = 0; r < n; ++r) {
          for (int c = 0; c < n; ++c) {
            int y = r, x = f ? n - 1 - c : c;
            for (int k = 0; k < t; ++k) {
              int old = y;
              y = x;
              x = n - 1 - old;
            }
            mask = 2 * mask + input[y][x] - '0';
          }
        }
        int &i = table[n - 2][mask];
        if (i >= 0 && rules[i].second != out) {
          throw std::invalid_argument("inconsistent patch rules");
        }
        i = int(j);
      }
    }
  }
  while (steps--) {
    int n = h % 2 == 0 ? 2 : 3;
    if (h % n) {
      return {};
    }
    std::int64_t side = std::int64_t(h / n) * (n + 1);
    if (side > cap || side * side > INT32_MAX - 1) {
      throw std::length_error("enlarged size");
    }
    Bits b(side, std::string(side, '0'));
    for (int r = 0; r < h; r += n) {
      for (int c = 0; c < h; c += n) {
        int mask = 0;
        for (int i = 0; i < n; ++i) {
          for (int k = 0; k < n; ++k) {
            mask = 2 * mask + a[r + i][c + k] - '0';
          }
        }
        int id = table[n - 2][mask];
        if (id < 0) {
          return {};
        }
        for (int i = 0; i <= n; ++i) {
          b[r / n * (n + 1) + i].replace(c / n * (n + 1), n + 1, rules[id].second[i]);
        }
      }
    }
    a.swap(b);
    h = side;
  }
  return a;
}
} // namespace eez::daily::board
