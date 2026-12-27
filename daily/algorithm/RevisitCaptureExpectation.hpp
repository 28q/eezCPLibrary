// https://28q.github.io/eezCPLibrary/daily/algorithm/RevisitCaptureExpectation.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RevisitCaptureExpectation.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct CaptureWalk {
  long double expected;
  std::string path;
};
inline std::optional<CaptureWalk>
revisit_capture_expectation(const std::vector<std::vector<long double>> &a, Cell start, int steps) {
  auto [h, w] = detail::shape(a);
  if (start.r < 0 || start.c < 0 || start.r >= h || start.c >= w || steps < 0 || steps > 12) {
    throw std::invalid_argument("walk bounds");
  }
  for (auto &r : a) {
    for (auto x : r) {
      if (!(x >= 0 && x <= 1)) {
        throw std::invalid_argument("probability");
      }
    }
  }
  std::vector<long double> failure(h * w, 1.L);
  std::string path;
  std::optional<CaptureWalk> best;
  auto f = [&](auto &&self, int r, int c, long double score) -> void {
    if (int(path.size()) == steps) {
      if (!best || best->expected < score) {
        best = CaptureWalk{score, path};
      }
      return;
    }
    for (int d = 0; d < 4; ++d) {
      int y = r + detail::dr[d], x = c + detail::dc[d];
      if (y < 0 || x < 0 || y >= h || x >= w) {
        continue;
      }
      int i = y * w + x;
      long double old = failure[i], gain = old * a[y][x];
      failure[i] = old - gain;
      path += "NESW"[d];
      self(self, y, x, score + gain);
      path.pop_back();
      failure[i] = old;
    }
  };
  f(f, start.r, start.c, 0.L);
  return best;
}
} // namespace eez::daily::board
