// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumOwnerPartitionReward.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumOwnerPartitionReward.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct OwnerRewardPartition {
  std::int64_t score = 0;
  std::vector<int> ends;
};
inline OwnerRewardPartition minimum_owner_partition_reward(const std::vector<int> &a,
                                                           const std::vector<int> &rewards) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.size() != rewards.size()) {
    throw std::invalid_argument("different lengths");
  }
  using P = std::pair<std::int64_t, int>;
  struct Group {
    int minimum;
    P predecessor, best;
  };
  std::vector<Group> st;
  int n = (int)a.size();
  std::vector<int> from(n + 1);
  OwnerRewardPartition out;
  for (int i = 0; i < n; ++i) {
    P pre{out.score, i};
    while (!st.empty() && a[st.back().minimum] >= a[i]) {
      pre = std::max(pre, st.back().predecessor);
      st.pop_back();
    }
    P best{pre.first + rewards[i], pre.second};
    if (!st.empty()) {
      best = std::max(best, st.back().best);
    }
    st.push_back({i, pre, best});
    out.score = best.first;
    from[i + 1] = best.second;
  }
  for (int i = n; i > 0; i = from[i]) {
    out.ends.push_back(i);
  }
  std::reverse(out.ends.begin(), out.ends.end());
  return out;
}
} // namespace eez::daily
