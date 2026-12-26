#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GoodSubarrayOverrideIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GoodSubarrayOverrideIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class GoodSubarrayOverrideIndex {
  using L = std::int64_t;
  int n_;
  std::size_t cap_ = 1;
  std::vector<int> v_, pre_, tree_;
  std::vector<L> acc_, tail_;
  int first(std::size_t p, int l, int r, int after, int z) const {
    if (r <= after || tree_[p] <= z) {
      return n_;
    }
    if (r - l == 1) {
      return l;
    }
    int m = l + (r - l) / 2;
    int x = first(2 * p, l, m, after, z);
    return x != n_ ? x : first(2 * p + 1, m, r, after, z);
  }

public:
  explicit GoodSubarrayOverrideIndex(const std::vector<int> &a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    n_ = (int)a.size();
    v_.resize(n_);
    pre_.resize(a.size() + 1);
    acc_.resize(a.size() + 1);
    tail_.resize(a.size() + 1);
    while (cap_ < a.size()) {
      cap_ *= 2;
    }
    tree_.assign(2 * cap_, 0);
    for (int i = 0; i < n_; ++i) {
      if (a[i] <= 0) {
        throw std::invalid_argument("nonpositive entry");
      }
      v_[i] = std::max(0, i + 1 - a[i]);
      tree_[cap_ + i] = v_[i];
      pre_[i + 1] = std::max(pre_[i], v_[i]);
      acc_[i + 1] = acc_[i] + pre_[i + 1];
    }
    for (std::size_t i = cap_; i-- > 1;) {
      tree_[i] = std::max(tree_[2 * i], tree_[2 * i + 1]);
    }
    std::vector<int> st;
    for (int i = n_; i-- > 0;) {
      while (!st.empty() && v_[st.back()] <= v_[i]) {
        st.pop_back();
      }
      int j = st.empty() ? n_ : st.back();
      tail_[i] = L(j - i) * v_[i] + tail_[j];
      st.push_back(i);
    }
  }
  L original() const { return L(n_) * (n_ + 1) / 2 - acc_.back(); }
  L with_point(int i, int x) const {
    if (i < 0 || i >= n_) {
      throw std::out_of_range("invalid position");
    }
    if (x <= 0) {
      throw std::invalid_argument("nonpositive replacement");
    }
    int z = std::max(pre_[i], i + 1 - x), j = first(1, 0, (int)cap_, i + 1, z);
    return L(n_) * (n_ + 1) / 2 - acc_[i] - L(j - i) * z - tail_[j];
  }
};
} // namespace eez::daily
