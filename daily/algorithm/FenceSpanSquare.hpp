// https://28q.github.io/eezCPLibrary/daily/algorithm/FenceSpanSquare.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FenceSpanSquare.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <unordered_map>
namespace eez::daily::board {
struct FenceSpanSquare {
  std::int64_t side;
  int y, x;
};
inline std::optional<FenceSpanSquare> fence_span_square(std::vector<int> a, std::vector<int> b) {
  bool tr = a.size() > b.size();
  if (tr) {
    a.swap(b);
  }
  auto norm = [](auto &v) {
    std::sort(v.begin(), v.end());
    v.erase(std::unique(v.begin(), v.end()), v.end());
  };
  norm(a);
  norm(b);
  std::unordered_map<std::int64_t, int> span;
  for (std::size_t i = 0; i < a.size(); ++i) {
    for (std::size_t j = 0; j < i; ++j) {
      span.emplace(std::int64_t(a[i]) - a[j], a[j]);
    }
  }
  std::optional<FenceSpanSquare> z;
  for (std::size_t i = 0; i < b.size(); ++i) {
    for (std::size_t j = 0; j < i; ++j) {
      auto v = std::int64_t(b[i]) - b[j];
      auto it = span.find(v);
      if (it != span.end() && (!z || z->side < v)) {
        z = FenceSpanSquare{v, tr ? b[j] : it->second, tr ? it->second : b[j]};
      }
    }
  }
  return z;
}
} // namespace eez::daily::board
