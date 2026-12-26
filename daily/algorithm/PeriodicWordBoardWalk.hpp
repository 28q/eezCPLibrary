// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicWordBoardWalk.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicWordBoardWalk.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline int periodic_word_board_walk(const Bits &a, const std::string &word, Cell start, Cell goal) {
  auto [h, w] = detail::shape(a);
  auto ok = [&](Cell v) { return v.r >= 0 && v.r < h && v.c >= 0 && v.c < w; };
  if (!ok(start) || !ok(goal) || word.empty() ||
      word.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() - 1)) {
    throw std::invalid_argument("start, goal, word");
  }
  if (a[start.r][start.c] != word[0]) {
    return -1;
  }
  int n = h * w, L = word.size();
  std::array<int, 256> where;
  where.fill(-1);
  bool unique = true;
  for (int i = 0; i < L; ++i) {
    auto x = static_cast<unsigned char>(word[i]);
    if (where[x] >= 0) {
      unique = false;
    }
    where[x] = i;
  }
  int z = unique ? 1 : L;
  if (std::int64_t(n) * z >= std::numeric_limits<int>::max()) {
    throw std::length_error("states");
  }
  std::vector<int> d(n * z, -1);
  std::queue<int> q;
  int s = (start.r * w + start.c) * z;
  d[s] = 0;
  q.push(s);
  while (!q.empty()) {
    int i = q.front();
    q.pop();
    int v = i / z, r = v / w, c = v % w;
    if (Cell{r, c} == goal) {
      return d[i];
    }
    int f = unique ? where[static_cast<unsigned char>(a[r][c])] : i % z;
    int t = (f + 1) % L;
    for (int k = 0; k < 4; ++k) {
      int y = r + detail::dr[k], x = c + detail::dc[k];
      if (y >= 0 && y < h && x >= 0 && x < w && a[y][x] == word[t]) {
        int j = (y * w + x) * z + (unique ? 0 : t);
        if (d[j] < 0) {
          d[j] = d[i] + 1;
          q.push(j);
        }
      }
    }
  }
  return -1;
}
} // namespace eez::daily::board
