// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictBowlEndpoints.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictBowlEndpoints.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include <utility>
namespace eez::daily {
inline std::vector<std::pair<int, int>> strict_bowl_endpoints(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::vector<int> st;
  std::vector<std::pair<int, int>> out;
  for (int r = 0; r < int(a.size()); ++r) {
    bool equal = false;
    while (!st.empty() && a[st.back()] <= a[r]) {
      int l = st.back();
      st.pop_back();
      if (r - l > 1) {
        out.emplace_back(l, r + 1);
      }
      if (a[l] == a[r]) {
        equal = true;
        break;
      }
    }
    if (!equal && !st.empty() && r - st.back() > 1) {
      out.emplace_back(st.back(), r + 1);
    }
    st.push_back(r);
  }
  return out;
}
} // namespace eez::daily
