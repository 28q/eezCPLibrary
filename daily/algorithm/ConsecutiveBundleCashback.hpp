// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveBundleCashback.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveBundleCashback.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ConsecutiveCashbackPlan {
  std::int64_t cost = 0;
  std::vector<int> starts;
};
inline ConsecutiveCashbackPlan consecutive_bundle_cashback(const std::vector<int> &a, int c) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (c <= 0) {
    throw std::invalid_argument("invalid bundle size");
  }
  int n = (int)a.size();
  std::vector<std::int64_t> back(n + 1);
  std::vector<bool> choose(n + 1);
  std::deque<int> q;
  ConsecutiveCashbackPlan out;
  for (int i = 0; i < n; ++i) {
    if (a[i] < 0) {
      throw std::invalid_argument("negative price");
    }
    out.cost += a[i];
    while (!q.empty() && q.front() <= i - c) {
      q.pop_front();
    }
    while (!q.empty() && a[q.back()] >= a[i]) {
      q.pop_back();
    }
    q.push_back(i);
    back[i + 1] = back[i];
    if (i + 1 >= c && back[i + 1 - c] + a[q.front()] > back[i + 1]) {
      back[i + 1] = back[i + 1 - c] + a[q.front()];
      choose[i + 1] = true;
    }
  }
  out.cost -= back[n];
  for (int r = n; r > 0;) {
    if (choose[r]) {
      r -= c;
      out.starts.push_back(r);
    } else {
      --r;
    }
  }
  std::reverse(out.starts.begin(), out.starts.end());
  return out;
}
} // namespace eez::daily
