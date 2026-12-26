#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatingThresholdPackages.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatingThresholdPackages.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ThresholdPackage {
  int start;
  std::uint64_t count;
};
class RepeatingThresholdPackages {
  std::vector<ThresholdPackage> walk_;
  std::size_t loop_;

public:
  RepeatingThresholdPackages(const std::vector<int> &a, std::uint64_t target) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    if (a.empty() || target == 0) {
      throw std::invalid_argument("positive target and nonempty ring required");
    }
    int n = static_cast<int>(a.size());
    std::uint64_t sum = 0;
    for (int w : a) {
      if (w <= 0) {
        throw std::invalid_argument("nonpositive item");
      }
      sum += w;
    }
    auto laps = (target - 1) / sum, rem = target - laps * sum;
    std::uint64_t cur = 0;
    int right = 0;
    std::vector<int> next(n), seen(n, -1);
    std::vector<std::uint64_t> count(n);
    for (int i = 0; i < n; ++i) {
      while (cur < rem) {
        cur += a[right % n];
        ++right;
      }
      next[i] = right % n;
      count[i] = laps * static_cast<unsigned>(n) + static_cast<unsigned>(right - i);
      cur -= a[i];
    }
    int p = 0;
    while (seen[p] < 0) {
      seen[p] = static_cast<int>(walk_.size());
      walk_.push_back({p, count[p]});
      p = next[p];
    }
    loop_ = static_cast<std::size_t>(seen[p]);
  }
  ThresholdPackage at(std::uint64_t k) const {
    if (!k) {
      throw std::invalid_argument("box numbers start at one");
    }
    --k;
    if (k >= walk_.size()) {
      k = loop_ + (k - loop_) % (walk_.size() - loop_);
    }
    return walk_[static_cast<std::size_t>(k)];
  }
};
} // namespace eez::daily
