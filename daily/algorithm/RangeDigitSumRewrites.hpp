#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RangeDigitSumRewrites.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RangeDigitSumRewrites.hpp.html
#include <cstddef>
#include <limits>
#include <set>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class RangeDigitSumRewrites {
  std::vector<int> a_;
  std::set<int> active_;

public:
  explicit RangeDigitSumRewrites(const std::vector<int> &a) : a_(a) {
    static_assert(std::numeric_limits<int>::digits == 31, "32-bit int required");
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    for (int i = 0; i < static_cast<int>(a.size()); ++i) {
      if (a[i] < 0) {
        throw std::invalid_argument("negative value");
      }
      if (a[i] >= 10) {
        active_.insert(i);
      }
    }
  }
  int at(int i) const { return a_.at(static_cast<std::size_t>(i)); }
  int apply(int l, int r) {
    if (l < 0 || l > r || r > static_cast<int>(a_.size())) {
      throw std::out_of_range("bad interval");
    }
    int count = 0;
    for (auto it = active_.lower_bound(l); it != active_.end() && *it < r;) {
      int i = *it, x = a_[i], sum = 0;
      while (x) {
        sum += x % 10;
        x /= 10;
      }
      a_[i] = sum;
      ++count;
      if (sum < 10) {
        it = active_.erase(it);
      } else {
        ++it;
      }
    }
    return count;
  }
};
} // namespace eez::daily
