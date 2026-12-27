// https://28q.github.io/eezCPLibrary/daily/algorithm/BoundaryMaxColorHistogram.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BoundaryMaxColorHistogram.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::map<int, std::int64_t> boundary_max_color_histogram(const std::vector<int> &left,
                                                                const std::vector<int> &top) {
  if (left.empty() || top.empty() || left[0] != top[0]) {
    throw std::invalid_argument("boundaries");
  }
  using I = std::int64_t;
  if (left.size() > std::size_t(std::numeric_limits<int>::max()) ||
      top.size() > std::size_t(std::numeric_limits<int>::max())) {
    throw std::length_error("boundaries");
  }
  std::map<int, I> out;
  std::map<int, std::pair<I, I>> f;
  ++out[left[0]];
  int m = std::numeric_limits<int>::min();
  for (std::size_t i = 1; i < left.size(); ++i) {
    ++out[left[i]];
    m = std::max(m, left[i]);
    ++f[m].first;
  }
  m = std::numeric_limits<int>::min();
  for (std::size_t j = 1; j < top.size(); ++j) {
    ++out[top[j]];
    m = std::max(m, top[j]);
    ++f[m].second;
  }
  I r = 0, c = 0, last = 0;
  for (auto [v, z] : f) {
    r += z.first;
    c += z.second;
    I now = r * c;
    if (now > last) {
      out[v] += now - last;
    }
    last = now;
  }
  return out;
}
} // namespace eez::daily::board
