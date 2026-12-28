// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestMeanWindowByStart.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BestMeanWindowByStart.hpp.html
#pragma once
#include "../math/RationalCompare.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct BestStartMean {
  std::int64_t sum;
  int end;
};
inline std::vector<BestStartMean> best_mean_window_by_start(const std::vector<int> &a) {
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  struct B {
    std::int64_t sum;
    int len;
  };
  std::vector<B> stack;
  std::vector<BestStartMean> out(n);
  for (int i = n; i-- > 0;) {
    B b{a[i], 1};
    while (!stack.empty() &&
           rational_compare(b.sum, b.len, stack.back().sum, stack.back().len) <= 0) {
      b.sum += stack.back().sum;
      b.len += stack.back().len;
      stack.pop_back();
    }
    stack.push_back(b);
    out[i] = {b.sum, i + b.len};
  }
  return out;
}
} // namespace eez::daily
