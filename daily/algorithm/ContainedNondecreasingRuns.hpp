// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ContainedNondecreasingRuns.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ContainedNondecreasingRuns.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
namespace eez::daily {
class ContainedNondecreasingRuns {
  std::vector<int> end_;
  std::vector<std::int64_t> prefix_;

public:
  explicit ContainedNondecreasingRuns(const std::vector<int> &a) {
    if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("sequence too long");
    }
    int n = int(a.size());
    end_.resize(n);
    prefix_.resize(n + 1);
    for (int i = n - 1; i >= 0; --i) {
      end_[i] = i + 1 < n && a[i] <= a[i + 1] ? end_[i + 1] : i + 1;
    }
    int w = 0;
    for (int i = 0; i < n; ++i) {
      w = i && a[i - 1] <= a[i] ? w + 1 : 1;
      prefix_[i + 1] = prefix_[i] + w;
    }
  }
  std::int64_t count(int l, int r) const {
    if (l < 0 || l > r || r > int(end_.size())) {
      throw std::out_of_range("invalid range");
    }
    if (l == r) {
      return 0;
    }
    int e = std::min(r, end_[l]);
    std::int64_t t = e - l;
    return t * (t + 1) / 2 + prefix_[r] - prefix_[e];
  }
};
} // namespace eez::daily
