#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ConsecutiveWindowRepairIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ConsecutiveWindowRepairIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class ConsecutiveWindowRepairIndex {
  using I = std::int64_t;
  using P = std::pair<int, int>;
  int n_, k_, w_;
  std::vector<int> cost_;
  std::vector<I> tail_;
  std::vector<P> rmq_;
  P min_at(int l, int r) const {
    P best{std::numeric_limits<int>::max(), 0};
    for (l += w_, r += w_; l < r; l /= 2, r /= 2) {
      if (l & 1) {
        best = std::min(best, rmq_[l++]);
      }
      if (r & 1) {
        best = std::min(best, rmq_[--r]);
      }
    }
    return best;
  }

public:
  ConsecutiveWindowRepairIndex(const std::vector<int> &a, int k) : k_(k) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    n_ = static_cast<int>(a.size());
    if (k <= 0 || k > n_) {
      throw std::invalid_argument("invalid window length");
    }
    w_ = n_ - k + 1;
    std::map<I, int> freq;
    std::multiset<int> counts;
    auto edit = [&](int i, int d) {
      I key = static_cast<I>(a[i]) - i;
      int &f = freq[key];
      if (f) {
        counts.erase(counts.find(f));
      }
      f += d;
      if (f) {
        counts.insert(f);
      } else {
        freq.erase(key);
      }
    };
    for (int i = 0; i < n_; ++i) {
      edit(i, 1);
      if (i >= k) {
        edit(i - k, -1);
      }
      if (i + 1 >= k) {
        cost_.push_back(k - *counts.rbegin());
      }
    }
    rmq_.resize(2 * w_);
    tail_.resize(w_ + 1);
    std::vector<int> st;
    for (int i = w_ - 1; i >= 0; --i) {
      while (!st.empty() && cost_[st.back()] >= cost_[i]) {
        st.pop_back();
      }
      int j = st.empty() ? w_ : st.back();
      tail_[i] = static_cast<I>(j - i) * cost_[i] + tail_[j];
      st.push_back(i);
      rmq_[w_ + i] = {cost_[i], i};
    }
    for (int i = w_ - 1; i > 0; --i) {
      rmq_[i] = std::min(rmq_[2 * i], rmq_[2 * i + 1]);
    }
  }
  int window_cost(int i) const {
    if (i < 0 || i >= w_) {
      throw std::out_of_range("window start");
    }
    return cost_[i];
  }
  I prefix_repair_total(int l, int r) const {
    if (l < 0 || r < l || r > n_) {
      throw std::out_of_range("range");
    }
    if (r - l < k_) {
      return 0;
    }
    int end = r - k_ + 1;
    auto [c, m] = min_at(l, end);
    return tail_[l] - tail_[m] + static_cast<I>(end - m) * c;
  }
};
} // namespace eez::daily
