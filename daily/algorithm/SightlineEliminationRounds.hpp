// https://28q.github.io/eezCPLibrary/daily/algorithm/SightlineEliminationRounds.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SightlineEliminationRounds.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct SightlineRounds {
  std::int64_t total = 0;
  std::vector<std::int64_t> sums;
};
inline SightlineRounds sightline_elimination_rounds(const Matrix &a) {
  auto [h, w] = detail::shape(a);
  int n = h * w;
  SightlineRounds ans;
  if (!n) {
    return ans;
  }
  std::vector<std::array<int, 4>> nb(n);
  std::vector<int> cand(n), tag(n, -1);
  std::vector<bool> alive(n, true);
  std::int64_t sum = 0;
  for (int i = 0; i < n; ++i) {
    if (a[i / w][i % w] < 1) {
      throw std::invalid_argument("nonpositive skill");
    }
    sum += a[i / w][i % w];
    cand[i] = i;
    for (int d = 0; d < 4; ++d) {
      int r = i / w + detail::dr[d], c = i % w + detail::dc[d];
      nb[i][d] = (r >= 0 && c >= 0 && r < h && c < w) ? r * w + c : -1;
    }
  }
  for (int round = 0;; ++round) {
    if (ans.total > INT64_MAX - sum) {
      throw std::overflow_error("total interest");
    }
    ans.sums.push_back(sum);
    ans.total += sum;
    std::vector<int> gone;
    for (int i : cand) {
      if (!alive[i]) {
        continue;
      }
      int count = 0;
      std::int64_t s = 0;
      for (int j : nb[i]) {
        if (j >= 0) {
          ++count;
          s += a[j / w][j % w];
        }
      }
      if (std::int64_t(a[i / w][i % w]) * count < s) {
        gone.push_back(i);
      }
    }
    if (gone.empty()) {
      return ans;
    }
    cand.clear();
    for (int i : gone) {
      alive[i] = false;
      sum -= a[i / w][i % w];
    }
    for (int i : gone) {
      for (int d = 0; d < 4; ++d) {
        int j = nb[i][d];
        if (j >= 0) {
          nb[j][(d + 2) % 4] = nb[i][(d + 2) % 4];
          if (alive[j] && tag[j] != round) {
            tag[j] = round;
            cand.push_back(j);
          }
        }
      }
    }
  }
}
} // namespace eez::daily::board
