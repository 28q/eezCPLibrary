#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComingOfAgeStoneGifts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ComingOfAgeStoneGifts.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t> coming_of_age_stone_gifts(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::vector<std::int64_t> delta(a.size() + 1), ans;
  int n = (int)a.size();
  std::int64_t giving = 0;
  for (int i = 0; i < n; ++i) {
    if (a[i] < 0) {
      throw std::invalid_argument("negative inventory");
    }
    giving += delta[i];
    auto total = a[i] + giving;
    int t = (int)std::min<std::int64_t>(n - i - 1, total);
    ++delta[i + 1];
    --delta[i + 1 + t];
    ans.push_back(total - t);
  }
  return ans;
}
} // namespace eez::daily
