// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FaceRunCappedRollCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FaceRunCappedRollCounts.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct FaceRollTotals {
  int total;
  std::vector<int> ending;
};
inline FaceRollTotals face_run_capped_roll_counts(int n, const std::vector<int> &cap) {
  using I = std::int64_t;
  constexpr int mod = 1000000007;
  if (n < 0) {
    throw std::invalid_argument("negative length");
  }
  if (n > std::numeric_limits<int>::max() / 2 ||
      cap.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("dimension too large");
  }
  for (int r : cap) {
    if (r < 0) {
      throw std::invalid_argument("negative cap");
    }
  }
  std::vector<int> total(n + 1);
  total[0] = 1;
  std::vector<std::vector<int>> end(cap.size(), std::vector<int>(n + 1));
  for (int t = 1; t <= n; ++t) {
    I sum = 0;
    for (std::size_t j = 0; j < cap.size(); ++j) {
      I count = total[t - 1];
      if (cap[j] < t) {
        int z = t - 1 - cap[j];
        count -= I(total[z]) - end[j][z];
      }
      end[j][t] = int((count + mod) % mod);
      sum += end[j][t];
    }
    total[t] = int(sum % mod);
  }
  std::vector<int> ends;
  for (const auto &x : end) {
    ends.push_back(x[n]);
  }
  return {total[n], ends};
}
} // namespace eez::daily
