// https://28q.github.io/eezCPLibrary/daily/algorithm/ComfortableCowClosure.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComfortableCowClosure.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <set>
namespace eez::daily::board {
inline std::vector<std::size_t> comfortable_cow_closure(const std::vector<Cell> &requested) {
  using Pt = std::pair<std::int64_t, std::int64_t>;
  std::set<Pt> occupied, manual;
  std::queue<Pt> work;
  auto place = [&](Pt p) {
    if (!occupied.insert(p).second) {
      return;
    }
    work.push(p);
    auto [r, c] = p;
    for (int d = 0; d < 4; ++d) {
      Pt q{r + detail::dr[d], c + detail::dc[d]};
      if (occupied.contains(q)) {
        work.push(q);
      }
    }
  };
  std::vector<std::size_t> out;
  out.reserve(requested.size());
  for (auto [i, j] : requested) {
    Pt p{i, j};
    manual.insert(p);
    place(p);
    while (!work.empty()) {
      auto [r, c] = work.front();
      work.pop();
      int cnt = 0;
      Pt missing{};
      for (int d = 0; d < 4; ++d) {
        Pt v{r + detail::dr[d], c + detail::dc[d]};
        if (occupied.contains(v)) {
          ++cnt;
        } else {
          missing = v;
        }
      }
      if (cnt == 3) {
        place(missing);
      }
    }
    out.push_back(occupied.size() - manual.size());
  }
  return out;
}
} // namespace eez::daily::board
