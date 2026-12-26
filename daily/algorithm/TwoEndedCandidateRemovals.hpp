#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoEndedCandidateRemovals.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoEndedCandidateRemovals.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct CandidateRemovalTrace {
  std::int64_t total;
  std::vector<int> order;
};
// Each round: choose minimum (cost, original index) among first/last c survivors.
inline CandidateRemovalTrace two_ended_candidate_removals(const std::vector<int> &a, int k, int c) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many values");
  }
  const int n = static_cast<int>(a.size());
  if (k < 0 || k > n || c <= 0) {
    throw std::invalid_argument("invalid candidates or steps");
  }
  using Key = std::pair<int, int>;
  using Heap = std::priority_queue<Key, std::vector<Key>, std::greater<Key>>;
  Heap left, right;
  int l = 0, r = n;
  for (int j = 0; j < c && l < r; ++j) {
    left.emplace(a[l], l);
    ++l;
  }
  for (int j = 0; j < c && l < r; ++j) {
    --r;
    right.emplace(a[r], r);
  }
  CandidateRemovalTrace ans{0, {}};
  ans.order.reserve(k);
  for (int j = 0; j < k; ++j) {
    const bool take_left = right.empty() || (!left.empty() && left.top() < right.top());
    auto &heap = take_left ? left : right;
    const auto [v, i] = heap.top();
    heap.pop();
    ans.total += v;
    ans.order.push_back(i);
    if (l < r) {
      if (take_left) {
        left.emplace(a[l], l);
        ++l;
      } else {
        --r;
        right.emplace(a[r], r);
      }
    }
  }
  return ans;
}
} // namespace eez::daily
