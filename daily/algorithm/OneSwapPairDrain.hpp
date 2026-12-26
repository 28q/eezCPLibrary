// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneSwapPairDrain.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneSwapPairDrain.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct PairDrainPlan {
  int swap_left = -1;
  std::vector<int> edge_count;
};
inline std::optional<PairDrainPlan> one_swap_pair_drain(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = (int)a.size();
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative pile");
    }
  }
  std::vector<int> pre(n + 1, -1), suf(n + 1, -1);
  pre[0] = suf[n] = 0;
  for (int i = 0; i < n; ++i) {
    if (pre[i] >= 0 && a[i] >= pre[i]) {
      pre[i + 1] = a[i] - pre[i];
    }
  }
  for (int i = n - 1; i >= 0; --i) {
    if (suf[i + 1] >= 0 && a[i] >= suf[i + 1]) {
      suf[i] = a[i] - suf[i + 1];
    }
  }
  PairDrainPlan out;
  if (pre[n] != 0) {
    for (int i = 0; i + 1 < n; ++i) {
      if (pre[i] >= 0 && suf[i + 2] >= 0 && a[i + 1] >= pre[i] && a[i] >= suf[i + 2] &&
          a[i + 1] - pre[i] == a[i] - suf[i + 2]) {
        out.swap_left = i;
        break;
      }
    }
    if (out.swap_left < 0) {
      return std::nullopt;
    }
  }
  int left = 0;
  for (int i = 0; i + 1 < n; ++i) {
    int j = i;
    if (out.swap_left >= 0) {
      if (i == out.swap_left) {
        j = i + 1;
      } else if (i == out.swap_left + 1) {
        j = i - 1;
      }
    }
    left = a[j] - left;
    out.edge_count.push_back(left);
  }
  return out;
}
} // namespace eez::daily
