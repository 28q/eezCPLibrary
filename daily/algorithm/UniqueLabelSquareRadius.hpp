// https://28q.github.io/eezCPLibrary/daily/algorithm/UniqueLabelSquareRadius.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniqueLabelSquareRadius.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct UniqueSquareLabels {
  bool possible;
  std::vector<int> ids;
  std::optional<std::int64_t> first_bad;
};
inline UniqueSquareLabels unique_label_square_radius(const std::vector<Cell> &p,
                                                     const std::vector<int> &labels) {
  if (p.size() != labels.size()) {
    throw std::invalid_argument("labels");
  }
  if (p.size() > std::size_t(std::numeric_limits<int>::max())) {
    throw std::length_error("size");
  }
  using I = std::int64_t;
  constexpr I inf = std::numeric_limits<I>::max();
  std::map<int, I> nearest;
  I bad = inf;
  auto d = [](Cell q) {
    return std::max(std::abs(std::int64_t(q.r)), std::abs(std::int64_t(q.c)));
  };
  for (std::size_t i = 0; i < p.size(); ++i) {
    I v = d(p[i]);
    auto [it, fresh] = nearest.emplace(labels[i], v);
    if (!fresh) {
      bad = std::min(bad, std::max(it->second, v));
      it->second = std::min(it->second, v);
    }
  }
  UniqueSquareLabels z{bad != 0, {}, std::nullopt};
  if (bad != inf) {
    z.first_bad = bad;
  }
  for (int i = 0; i < int(p.size()); ++i) {
    if (d(p[i]) < bad) {
      z.ids.push_back(i);
    }
  }
  return z;
}
} // namespace eez::daily::board
