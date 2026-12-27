// https://28q.github.io/eezCPLibrary/daily/algorithm/DynamicCornerSquareMultiset.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DynamicCornerSquareMultiset.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
class DynamicCornerSquareMultiset {
  std::map<int, std::map<int, int>> rows;
  int total = 0;

public:
  void add(Cell p) {
    if (total >= 1000000) {
      throw std::length_error("point inventory");
    }
    ++rows[p.r][p.c];
    ++total;
  }
  bool erase(Cell p) {
    auto r = rows.find(p.r);
    if (r == rows.end()) {
      return false;
    }
    auto c = r->second.find(p.c);
    if (c == r->second.end()) {
      return false;
    }
    if (--c->second == 0) {
      r->second.erase(c);
    }
    if (r->second.empty()) {
      rows.erase(r);
    }
    --total;
    return true;
  }
  std::int64_t count(Cell p) const {
    auto it = rows.find(p.r);
    if (it == rows.end()) {
      return 0;
    }
    std::int64_t ans = 0;
    for (auto [x, m] : it->second) {
      std::int64_t dx = std::int64_t(x) - p.c;
      if (dx == 0) {
        continue;
      }
      for (auto y : {std::int64_t(p.r) + dx, std::int64_t(p.r) - dx}) {
        if (y < INT32_MIN || y > INT32_MAX) {
          continue;
        }
        auto r = rows.find(int(y));
        if (r == rows.end()) {
          continue;
        }
        auto a = r->second.find(x), b = r->second.find(p.c);
        if (a != r->second.end() && b != r->second.end()) {
          ans += std::int64_t(m) * a->second * b->second;
        }
      }
    }
    return ans;
  }
};
} // namespace eez::daily::board
