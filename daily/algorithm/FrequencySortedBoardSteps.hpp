// https://28q.github.io/eezCPLibrary/daily/algorithm/FrequencySortedBoardSteps.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FrequencySortedBoardSteps.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<int> frequency_sorted_board_steps(Matrix a, Cell target, std::int32_t value,
                                                       int limit = 100) {
  auto [h, w] = detail::shape(a);
  if (!h || !w || h > 100 || w > 100 || target.r < 0 || target.c < 0 || limit < 0) {
    throw std::invalid_argument("dimensions");
  }
  for (auto &row : a) {
    for (auto x : row) {
      if (x < 0) {
        throw std::invalid_argument("negative cell");
      }
    }
  }
  for (int t = 0;; ++t) {
    if (target.r < h && target.c < w && a[target.r][target.c] == value) {
      return t;
    }
    if (t == limit || !h || !w) {
      return std::nullopt;
    }
    bool rows = h >= w;
    int n = rows ? h : w, len = rows ? w : h, width = 0;
    Matrix lists(n);
    for (int i = 0; i < n; ++i) {
      std::map<std::int32_t, int> histogram;
      for (int j = 0; j < len; ++j) {
        auto x = rows ? a[i][j] : a[j][i];
        if (x) {
          ++histogram[x];
        }
      }
      std::vector<std::pair<int, std::int32_t>> sorted;
      for (auto [x, f] : histogram) {
        sorted.push_back({f, x});
      }
      std::sort(sorted.begin(), sorted.end());
      for (auto [f, x] : sorted) {
        if (lists[i].size() == 100) {
          break;
        }
        lists[i].push_back(x);
        lists[i].push_back(f);
      }
      width = std::max(width, static_cast<int>(lists[i].size()));
    }
    h = rows ? n : width;
    w = rows ? width : n;
    Matrix next(h, std::vector<std::int32_t>(w));
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < static_cast<int>(lists[i].size()); ++j) {
        (rows ? next[i][j] : next[j][i]) = lists[i][j];
      }
    }
    a = std::move(next);
  }
}
} // namespace eez::daily::board
