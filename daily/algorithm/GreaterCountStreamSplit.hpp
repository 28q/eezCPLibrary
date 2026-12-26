#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GreaterCountStreamSplit.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GreaterCountStreamSplit.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::array<std::vector<int>, 2> greater_count_stream_split(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  auto coord = a;
  std::sort(coord.begin(), coord.end());
  coord.erase(std::unique(coord.begin(), coord.end()), coord.end());
  std::vector<int> tree(coord.size() + 1);
  std::array<std::vector<int>, 2> out;
  for (int i = 0; i < static_cast<int>(a.size()); ++i) {
    int j = 1 +
            static_cast<int>(std::lower_bound(coord.begin(), coord.end(), a[i]) - coord.begin()),
        sm = 0;
    for (int t = j; t; t -= t & -t) {
      sm += tree[t];
    }
    int bal = static_cast<int>(out[0].size()) - static_cast<int>(out[1].size()), delta = bal - sm;
    int side = i < 2 ? i : ((delta < 0 || (delta == 0 && bal > 0)) ? 1 : 0);
    out[side].push_back(i);
    for (int t = j; t < static_cast<int>(tree.size()); t += t & -t) {
      tree[t] += side ? -1 : 1;
    }
  }
  return out;
}
} // namespace eez::daily
