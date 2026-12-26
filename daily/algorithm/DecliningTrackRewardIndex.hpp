#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DecliningTrackRewardIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DecliningTrackRewardIndex.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
class DecliningTrackRewardIndex {
  using I = std::int64_t;
  std::vector<I> p_;

public:
  explicit DecliningTrackRewardIndex(const std::vector<int> &a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    p_.push_back(0);
    for (int x : a) {
      if (x <= 0) {
        throw std::invalid_argument("nonpositive track");
      }
      p_.push_back(p_.back() + x);
    }
  }
  std::pair<int, I> finish(int start, int u) const {
    int n = static_cast<int>(p_.size()) - 1;
    if (start < 0 || start >= n) {
      throw std::out_of_range("starting track");
    }
    auto begin = p_.begin() + start + 1;
    auto it = std::lower_bound(begin, p_.end(), p_[start] + static_cast<I>(u) + 1);
    auto score = [&](I end) {
      I d = 2 * (end - p_[start]) - (2 * static_cast<I>(u) + 1);
      return d < 0 ? -d : d;
    };
    if (it == p_.end() || (it != begin && score(*(it - 1)) <= score(*it))) {
      --it;
    }
    return {static_cast<int>(it - p_.begin()) - 1, *it - p_[start]};
  }
};
} // namespace eez::daily
