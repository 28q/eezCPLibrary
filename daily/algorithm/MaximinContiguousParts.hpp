// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximinContiguousParts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximinContiguousParts.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct MaximinContiguousPlan {
  std::int64_t minimum;
  std::vector<int> cuts;
};
inline MaximinContiguousPlan maximin_contiguous_parts(const std::vector<int> &a, int k) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  if (k <= 0 || k > n) {
    throw std::invalid_argument("invalid part count");
  }
  I total = 0;
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative part weight");
    }
    total += x;
  }
  auto enough = [&](I floor) {
    I s = 0;
    int count = 0;
    for (int x : a) {
      s += x;
      if (s >= floor) {
        s = 0;
        ++count;
      }
    }
    return count >= k;
  };
  I l = 0, r = total / k;
  while (l < r) {
    I m = l + (r - l + 1) / 2;
    if (enough(m)) {
      l = m;
    } else {
      r = m - 1;
    }
  }
  MaximinContiguousPlan q{l, {0}};
  I s = 0;
  for (int i = 0; i < n && int(q.cuts.size()) < k; ++i) {
    s += a[i];
    if (s >= l) {
      q.cuts.push_back(i + 1);
      s = 0;
    }
  }
  q.cuts.push_back(n);
  return q;
}
} // namespace eez::daily
