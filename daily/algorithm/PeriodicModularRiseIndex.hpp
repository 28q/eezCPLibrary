// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicModularRiseIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicModularRiseIndex.hpp.html
#pragma once
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
class PeriodicModularRiseIndex {
  int m;
  std::vector<std::int64_t> sum;
  std::vector<int> nonzero;
  int residue(int x) const {
    std::int64_t r = std::int64_t(x) % m;
    return int(r < 0 ? r + m : r);
  }

public:
  PeriodicModularRiseIndex(const std::vector<int> &d, int mod) : m(mod) {
    if (d.empty() || m <= 0) {
      throw std::invalid_argument("empty period or nonpositive modulus");
    }
    if (d.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
      throw std::length_error("period too long");
    }
    sum.push_back(0);
    nonzero.push_back(0);
    for (int v : d) {
      int x = residue(v);
      sum.push_back(sum.back() + x);
      nonzero.push_back(nonzero.back() + (x != 0));
    }
  }
  int count(int n, int start) const {
    if (n < 0) {
      throw std::invalid_argument("negative length");
    }
    if (n <= 1) {
      return 0;
    }
    int d = int(sum.size()) - 1, q = (n - 1) / d, r = (n - 1) % d;
    std::int64_t wraps = (sum.back() * q + sum[r] + residue(start)) / m;
    return int(std::int64_t(nonzero.back()) * q + nonzero[r] - wraps);
  }
};
} // namespace eez::daily
