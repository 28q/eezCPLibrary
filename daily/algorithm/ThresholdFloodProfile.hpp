// https://28q.github.io/eezCPLibrary/daily/algorithm/ThresholdFloodProfile.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThresholdFloodProfile.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <functional>
namespace eez::daily::board {
class ThresholdFloodProfile {
  std::vector<int> order_;

public:
  ThresholdFloodProfile(const Matrix &a, Cell s) {
    auto [h, w] = detail::shape(a);
    if (s.r < 0 || s.r >= h || s.c < 0 || s.c >= w) {
      throw std::invalid_argument("source");
    }
    std::vector<bool> seen(h * w);
    using P = std::pair<int, int>;
    std::priority_queue<P, std::vector<P>, std::greater<P>> q;
    auto push = [&](int r, int c) {
      int v = r * w + c;
      if (!seen[v]) {
        seen[v] = true;
        q.push({a[r][c], v});
      }
    };
    push(s.r, s.c);
    int high = std::numeric_limits<int>::min();
    while (!q.empty()) {
      auto [x, v] = q.top();
      q.pop();
      high = std::max(high, x);
      order_.push_back(high);
      for (int i = 0; i < 4; ++i) {
        int y = v / w + detail::dr[i], c = v % w + detail::dc[i];
        if (y >= 0 && y < h && c >= 0 && c < w) {
          push(y, c);
        }
      }
    }
  }
  int count_below(std::int64_t k) const {
    return static_cast<int>(std::lower_bound(order_.begin(), order_.end(), k) - order_.begin());
  }
};
} // namespace eez::daily::board
