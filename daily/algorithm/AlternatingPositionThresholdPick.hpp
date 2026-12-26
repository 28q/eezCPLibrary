// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingPositionThresholdPick.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingPositionThresholdPick.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct AlternatingPositionPick {
  int threshold, parity;
  std::vector<int> indices;
};
inline AlternatingPositionPick alternating_position_threshold_pick(const std::vector<int> &a,
                                                                   int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = (int)a.size();
  if (k < 2 || k > n) {
    throw std::invalid_argument("need 2 through n positions");
  }
  auto keys = a;
  std::sort(keys.begin(), keys.end());
  keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
  auto test = [&](int t, int p, std::vector<int> *out) {
    int ct = 0;
    for (int i = 0; i < n && ct < k; ++i) {
      if (ct % 2 != p || a[i] <= t) {
        ++ct;
        if (out) {
          out->push_back(i);
        }
      }
    }
    return ct == k;
  };
  int lo = -1, hi = (int)keys.size() - 1;
  while (hi - lo > 1) {
    int m = (hi + lo) / 2;
    if (test(keys[m], 0, nullptr) || test(keys[m], 1, nullptr)) {
      hi = m;
    } else {
      lo = m;
    }
  }
  AlternatingPositionPick out{keys[hi], 0, {}};
  if (!test(out.threshold, 0, nullptr)) {
    out.parity = 1;
  }
  test(out.threshold, out.parity, &out.indices);
  return out;
}
} // namespace eez::daily
