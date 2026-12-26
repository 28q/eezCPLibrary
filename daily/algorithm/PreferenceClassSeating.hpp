// https://28q.github.io/eezCPLibrary/daily/algorithm/PreferenceClassSeating.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PreferenceClassSeating.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct ClassSeating {
  Matrix seats;
  std::int64_t score;
};
inline ClassSeating preference_class_seating(int n, const std::vector<int> &order,
                                             const std::vector<std::vector<int>> &liked) {
  if (n < 1 || std::int64_t(n) * n > std::numeric_limits<int>::max() - 1 ||
      order.size() != static_cast<std::size_t>(n * n) || liked.size() != order.size()) {
    throw std::invalid_argument("size");
  }
  int N = n * n;
  std::vector<bool> done(N);
  for (int a : order) {
    if (a < 0 || a >= N || done[a]) {
      throw std::invalid_argument("order");
    }
    done[a] = true;
    auto v = liked[a];
    if (v.size() > 4) {
      throw std::invalid_argument("list too long");
    }
    std::sort(v.begin(), v.end());
    if (!v.empty() &&
        (v.front() < 0 || v.back() >= N || std::adjacent_find(v.begin(), v.end()) != v.end())) {
      throw std::invalid_argument("liked IDs");
    }
  }
  ClassSeating out{Matrix(n, std::vector<std::int32_t>(n, -1)), 0};
  auto around = [&](int a, int r, int c) {
    int empty = 0, friends = 0;
    for (int d = 0; d < 4; ++d) {
      int y = r + detail::dr[d], x = c + detail::dc[d];
      if (y < 0 || y >= n || x < 0 || x >= n) {
        continue;
      }
      int u = out.seats[y][x];
      empty += u < 0;
      friends += std::find(liked[a].begin(), liked[a].end(), u) != liked[a].end();
    }
    return std::pair{friends, empty};
  };
  for (int a : order) {
    std::pair<int, int> best{-1, -1};
    Cell at{};
    for (int r = 0; r < n; ++r) {
      for (int c = 0; c < n; ++c) {
        if (out.seats[r][c] >= 0) {
          continue;
        }
        auto s = around(a, r, c);
        if (s > best) {
          best = s;
          at = {r, c};
        }
      }
    }
    out.seats[at.r][at.c] = a;
  }
  constexpr int score[] = {0, 1, 10, 100, 1000};
  for (int r = 0; r < n; ++r) {
    for (int c = 0; c < n; ++c) {
      out.score += score[around(out.seats[r][c], r, c).first];
    }
  }
  return out;
}
} // namespace eez::daily::board
