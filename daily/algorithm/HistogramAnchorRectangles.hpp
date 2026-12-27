// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HistogramAnchorRectangles.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HistogramAnchorRectangles.hpp.html
#pragma once
#include "SubarrayExtremaProfile.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <queue>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace eez::daily {
struct AnchorRectangle {
  std::int64_t area;
  int l, r;
};
inline std::vector<AnchorRectangle> histogram_anchor_rectangles(const std::vector<int> &h) {
  using I = std::int64_t;
  if (h.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  for (int x : h) {
    if (x < 0) {
      throw std::invalid_argument("negative height");
    }
  }
  int n = int(h.size());
  SubarrayExtremaProfile<int> owners(h);
  using T = std::tuple<I, int, int>;
  std::vector<std::vector<T>> bucket(n);
  for (int i = 0; i < n; ++i) {
    auto p = owners.span(i);
    int l = int(p.left), r = int(p.right);
    bucket[l].emplace_back(I(r - l) * h[i], l, r);
  }
  std::priority_queue<T> heap;
  std::vector<AnchorRectangle> out;
  for (int i = 0; i < n; ++i) {
    for (auto v : bucket[i]) {
      heap.push(v);
    }
    while (std::get<2>(heap.top()) <= i) {
      heap.pop();
    }
    auto [s, l, r] = heap.top();
    out.push_back({s, l, r});
  }
  return out;
}
} // namespace eez::daily
