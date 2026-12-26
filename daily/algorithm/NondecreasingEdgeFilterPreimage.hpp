#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NondecreasingEdgeFilterPreimage.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NondecreasingEdgeFilterPreimage.hpp.html
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
// Filter emits first entry and each later entry at least as large as its immediate predecessor.
inline std::vector<int> nondecreasing_edge_filter_preimage(const std::vector<int> &output) {
  if (output.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many items");
  }
  std::vector<int> a;
  for (int x : output) {
    if (!a.empty() && a.back() > x) {
      a.push_back(x);
    }
    a.push_back(x);
  }
  return a;
}
} // namespace eez::daily
