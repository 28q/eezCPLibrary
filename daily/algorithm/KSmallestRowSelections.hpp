// https://28q.github.io/eezCPLibrary/daily/algorithm/KSmallestRowSelections.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/KSmallestRowSelections.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <tuple>
namespace eez::daily::board {
inline std::vector<std::int64_t> k_smallest_row_selections(const Matrix &rows, int k) {
  if (k < 0 || rows.size() > std::size_t(std::numeric_limits<int>::max())) {
    throw std::invalid_argument("budget");
  }
  if (!k) {
    return {};
  }
  using I = std::int64_t;
  using E = std::tuple<I, int, std::size_t>;
  std::vector<I> d{0};
  for (auto &r : rows) {
    if (!std::is_sorted(r.begin(), r.end())) {
      throw std::invalid_argument("unsorted row");
    }
    if (r.empty()) {
      d.clear();
      continue;
    }
    std::priority_queue<E, std::vector<E>, std::greater<E>> q;
    for (int i = 0; i < int(d.size()); ++i) {
      q.emplace(d[i] + r[0], i, 0);
    }
    std::vector<I> v;
    while (!q.empty() && int(v.size()) < k) {
      auto [x, i, j] = q.top();
      q.pop();
      v.push_back(x);
      if (j + 1 < r.size()) {
        q.emplace(d[i] + r[j + 1], i, j + 1);
      }
    }
    d.swap(v);
  }
  return d;
}
} // namespace eez::daily::board
