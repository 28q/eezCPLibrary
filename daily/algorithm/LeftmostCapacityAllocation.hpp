#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftmostCapacityAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostCapacityAllocation.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class LeftmostCapacityAllocation {
  int n_;
  std::size_t cap_ = 1;
  std::vector<int> tree_;

public:
  explicit LeftmostCapacityAllocation(const std::vector<int> &a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    for (int x : a) {
      if (x < 0) {
        throw std::invalid_argument("negative capacity");
      }
    }
    n_ = static_cast<int>(a.size());
    while (cap_ < a.size()) {
      cap_ *= 2;
    }
    tree_.assign(2 * cap_, -1);
    std::copy(a.begin(), a.end(), tree_.begin() + cap_);
    for (std::size_t i = cap_; i-- > 1;) {
      tree_[i] = std::max(tree_[2 * i], tree_[2 * i + 1]);
    }
  }
  std::optional<int> request(int amount) {
    if (amount < 0) {
      throw std::invalid_argument("negative amount");
    }
    if (tree_[1] < amount) {
      return std::nullopt;
    }
    std::size_t p = 1;
    while (p < cap_) {
      p *= 2;
      if (tree_[p] < amount) {
        ++p;
      }
    }
    int idx = static_cast<int>(p - cap_);
    tree_[p] -= amount;
    while (p > 1) {
      p /= 2;
      tree_[p] = std::max(tree_[2 * p], tree_[2 * p + 1]);
    }
    return idx;
  }
  int remaining(int i) const {
    if (i < 0 || i >= n_) {
      throw std::out_of_range("invalid slot");
    }
    return tree_[cap_ + i];
  }
};
} // namespace eez::daily
