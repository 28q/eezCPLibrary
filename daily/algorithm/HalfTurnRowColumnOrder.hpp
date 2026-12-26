// https://28q.github.io/eezCPLibrary/daily/algorithm/HalfTurnRowColumnOrder.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HalfTurnRowColumnOrder.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::pair<std::vector<int>, std::vector<int>>>
half_turn_row_column_order(const Bits &g) {
  auto [h, w] = detail::shape(g);
  if (h < 1 || w < 1 || h > 12 || w > 12) {
    throw std::invalid_argument("size 1..12");
  }
  std::vector<int> rows(h, -1);
  using Result = std::pair<std::vector<int>, std::vector<int>>;
  auto cols = [&]() -> std::optional<Result> {
    std::map<std::string, std::vector<int>> m;
    for (int j = 0; j < w; ++j) {
      std::string word;
      for (int r : rows) {
        word += g[r][j];
      }
      m[word].push_back(j);
    }
    std::vector<int> c(w, -1);
    int at = 0, middle = -1;
    for (auto const &[x, a] : m) {
      auto y = x;
      std::reverse(y.begin(), y.end());
      if (!m.contains(y) || m.find(y)->second.size() != a.size()) {
        return std::nullopt;
      }
      if (x > y) {
        continue;
      }
      if (x == y) {
        std::size_t i = 0;
        for (; i + 1 < a.size(); i += 2) {
          c[at] = a[i];
          c[w - 1 - at] = a[i + 1];
          ++at;
        }
        if (i < a.size()) {
          if (middle >= 0) {
            return std::nullopt;
          }
          middle = a[i];
        }
      } else {
        auto const &b = m.at(y);
        for (std::size_t i = 0; i < a.size(); ++i) {
          c[at] = a[i];
          c[w - 1 - at] = b[i];
          ++at;
        }
      }
    }
    if (w & 1) {
      c[w / 2] = middle;
    }
    return Result{rows, c};
  };
  auto rec = [&](auto &&self, unsigned mask, int depth) -> std::optional<Result> {
    if (!mask) {
      return cols();
    }
    int i = std::countr_zero(mask);
    mask ^= 1u << i;
    for (int j = i + 1; j < h; ++j) {
      if ((mask >> j) & 1u) {
        rows[depth] = i;
        rows[h - 1 - depth] = j;
        if (auto found = self(self, mask ^ (1u << j), depth + 1)) {
          return found;
        }
      }
    }
    return std::nullopt;
  };
  unsigned full = (1u << h) - 1;
  if (!(h & 1)) {
    return rec(rec, full, 0);
  }
  for (int center = 0; center < h; ++center) {
    rows[h / 2] = center;
    if (auto found = rec(rec, full ^ (1u << center), 0)) {
      return found;
    }
  }
  return std::nullopt;
}
} // namespace eez::daily::board
