// https://28q.github.io/eezCPLibrary/daily/algorithm/UnstackAndPileCubes.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnstackAndPileCubes.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
class UnstackAndPileCubes {
  std::vector<std::vector<int>> s;
  std::vector<int> loc, pos;

public:
  explicit UnstackAndPileCubes(int n) {
    if (n < 0) {
      throw std::invalid_argument("cubes");
    }
    s.resize(n);
    loc.resize(n);
    pos.resize(n);
    for (int i = 0; i < n; ++i) {
      s[i].push_back(i);
      loc[i] = i;
    }
  }
  void move(int a, int b) {
    int n = s.size();
    if (a < 0 || a >= n || b < -1 || b >= n) {
      throw std::out_of_range("cube");
    }
    int p = loc[a], i = pos[a];
    if (a == b || (b < 0 && i == 0) || (b >= 0 && p == loc[b] && i > pos[b])) {
      return;
    }
    while (int(s[p].size()) > i + 1) {
      int t = s[p].back();
      s[p].pop_back();
      s[t].push_back(t);
      pos[t] = 0;
      loc[t] = t;
    }
    s[p].pop_back();
    int to = b < 0 ? a : loc[b];
    loc[a] = to;
    pos[a] = s[to].size();
    s[to].push_back(a);
  }
  std::vector<std::vector<int>> piles() const {
    std::vector<std::vector<int>> r;
    for (auto const &v : s) {
      if (!v.empty()) {
        r.push_back(v);
      }
    }
    return r;
  }
};
} // namespace eez::daily::board
