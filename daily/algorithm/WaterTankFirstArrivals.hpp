#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WaterTankFirstArrivals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WaterTankFirstArrivals.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t> water_tank_first_arrivals(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::vector<std::pair<int, int>> st;
  std::int64_t total = 0;
  std::vector<std::int64_t> ans;
  for (int h : a) {
    if (h < 0) {
      throw std::invalid_argument("negative wall");
    }
    int count = 1;
    while (!st.empty() && st.back().first <= h) {
      auto [x, m] = st.back();
      st.pop_back();
      count += m;
      total -= std::int64_t(x) * m;
    }
    st.emplace_back(h, count);
    total += std::int64_t(h) * count;
    ans.push_back(total + 1);
  }
  return ans;
}
} // namespace eez::daily
