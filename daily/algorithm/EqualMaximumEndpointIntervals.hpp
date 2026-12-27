// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualMaximumEndpointIntervals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualMaximumEndpointIntervals.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<int> equal_maximum_endpoint_intervals(const std::vector<int> &a) {
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::vector<std::pair<int, int>> st;
  std::vector<int> out;
  out.reserve(a.size());
  for (int x : a) {
    while (!st.empty() && st.back().first < x) {
      st.pop_back();
    }
    if (st.empty() || st.back().first != x) {
      st.emplace_back(x, 0);
    }
    out.push_back(++st.back().second);
  }
  return out;
}
} // namespace eez::daily
