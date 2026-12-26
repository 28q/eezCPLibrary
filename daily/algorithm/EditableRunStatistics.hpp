#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EditableRunStatistics.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EditableRunStatistics.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <limits>
#include <set>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class EditableRunStatistics {
  std::vector<int> a_;
  std::set<int> cuts_;
  std::multiset<int> lengths_;
  std::int64_t total_ = 0;
  void change(int p, bool boundary) {
    int n = static_cast<int>(a_.size());
    if (p <= 0 || p >= n) {
      return;
    }
    auto it = cuts_.lower_bound(p);
    if ((*it == p) == boundary) {
      return;
    }
    auto weight = std::int64_t(p) * (n - p);
    if (boundary) {
      int r = *it, l = *std::prev(it);
      lengths_.erase(lengths_.find(r - l));
      lengths_.insert(p - l);
      lengths_.insert(r - p);
      cuts_.insert(it, p);
      total_ += weight;
    } else {
      int l = *std::prev(it), r = *std::next(it);
      lengths_.erase(lengths_.find(p - l));
      lengths_.erase(lengths_.find(r - p));
      lengths_.insert(r - l);
      cuts_.erase(it);
      total_ -= weight;
    }
  }

public:
  explicit EditableRunStatistics(const std::vector<int> &a) : a_(a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    if (a.size() > 3000000) {
      throw std::length_error("run-count sum domain exceeded");
    }
    int n = static_cast<int>(a.size());
    cuts_ = {0, n};
    total_ = std::int64_t(n) * (n + 1) / 2;
    if (n) {
      lengths_.insert(n);
    }
    for (int i = 1; i < n; ++i) {
      if (a[i - 1] != a[i]) {
        change(i, true);
      }
    }
  }
  void set(int i, int x) {
    if (i < 0 || static_cast<std::size_t>(i) >= a_.size()) {
      throw std::out_of_range("invalid position");
    }
    a_[i] = x;
    if (i) {
      change(i, a_[i - 1] != x);
    }
    if (i + 1 < static_cast<int>(a_.size())) {
      change(i + 1, x != a_[i + 1]);
    }
  }
  int longest() const { return lengths_.empty() ? 0 : *lengths_.rbegin(); }
  std::int64_t all_subarray_runs() const { return total_; }
};
} // namespace eez::daily
