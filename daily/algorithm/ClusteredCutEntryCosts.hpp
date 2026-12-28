// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ClusteredCutEntryCosts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ClusteredCutEntryCosts.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ClusteredCutPlan {
  std::int64_t cost;
  std::vector<int> starts;
};
inline std::optional<ClusteredCutPlan> clustered_cut_entry_costs(const std::vector<int> &a, int k,
                                                                 int dist) {
  using I = std::int64_t;
  using P = std::pair<int, int>;
  if (k < 1 || dist < 0) {
    throw std::invalid_argument("invalid block count or distance");
  }
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  if (k > n) {
    return std::nullopt;
  }
  if (k == 1) {
    return ClusteredCutPlan{a[0], {0}};
  }
  int wanted = k - 1, width = int(std::min<I>(n - 1, I(dist) + 1));
  if (width < wanted) {
    return std::nullopt;
  }
  std::set<P> lo, hi;
  I sum = 0;
  auto balance = [&]() {
    while (int(lo.size()) > wanted) {
      auto it = std::prev(lo.end());
      sum -= it->first;
      hi.insert(*it);
      lo.erase(it);
    }
    while (int(lo.size()) < wanted && !hi.empty()) {
      auto it = hi.begin();
      sum += it->first;
      lo.insert(*it);
      hi.erase(it);
    }
  };
  I best = std::numeric_limits<I>::max();
  int end = 0;
  for (int j = 1; j < n; ++j) {
    P p{a[j], j};
    if (lo.empty() || p <= *lo.rbegin()) {
      lo.insert(p);
      sum += p.first;
    } else {
      hi.insert(p);
    }
    if (j > width) {
      P q{a[j - width], j - width};
      if (lo.erase(q)) {
        sum -= q.first;
      } else {
        hi.erase(q);
      }
    }
    balance();
    if (j >= width && sum < best) {
      best = sum;
      end = j;
    }
  }
  std::vector<P> order;
  for (int i = end - width + 1; i <= end; ++i) {
    order.emplace_back(a[i], i);
  }
  std::sort(order.begin(), order.end());
  ClusteredCutPlan res{best + a[0], {0}};
  for (int i = 0; i < wanted; ++i) {
    res.starts.push_back(order[i].second);
  }
  std::sort(res.starts.begin(), res.starts.end());
  return res;
}
} // namespace eez::daily
